#include "audio/capture.h"

#include <cmath>
#include <cstdint>

#include "app/state.h"

// ksmedia.h do MinGW-w64 não fornece a definição deste GUID; definimos manualmente.
static const GUID GUID_KSDATAFORMAT_SUBTYPE_IEEE_FLOAT = {
    0x00000003, 0x0000, 0x0010,
    {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}
};

// PKEY_Device_FriendlyName (functiondiscoverykeys_devpkey.h evita dependência).
static const PROPERTYKEY PKEY_FRIENDLYNAME = {
    { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } },
    14
};

AudioCapture gAudio;

std::vector<AudioSourceInfo> EnumAudioSources() {
    std::vector<AudioSourceInfo> out;
    out.push_back({ L"", L"Saída padrão", false, true });

    IMMDeviceEnumerator* en = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  (void**)&en);
    if (FAILED(hr) || !en) return out;

    auto addFlow = [&](EDataFlow flow, bool isCapture) {
        IMMDeviceCollection* coll = nullptr;
        if (FAILED(en->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &coll)) || !coll)
            return;
        UINT count = 0;
        coll->GetCount(&count);
        for (UINT i = 0; i < count; ++i) {
            IMMDevice* dev = nullptr;
            if (FAILED(coll->Item(i, &dev)) || !dev) continue;

            std::wstring id;
            LPWSTR rawId = nullptr;
            if (SUCCEEDED(dev->GetId(&rawId)) && rawId) {
                id = rawId;
                CoTaskMemFree(rawId);
            }

            std::wstring name = L"(sem nome)";
            IPropertyStore* ps = nullptr;
            if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
                PROPVARIANT pv;
                PropVariantInit(&pv);
                if (SUCCEEDED(ps->GetValue(PKEY_FRIENDLYNAME, &pv)) &&
                    pv.vt == VT_LPWSTR && pv.pwszVal)
                    name = pv.pwszVal;
                PropVariantClear(&pv);
                ps->Release();
            }
            dev->Release();

            if (!id.empty()) {
                std::wstring label = (isCapture ? L"Entrada: " : L"Saída: ") + name;
                out.push_back({ id, label, isCapture, false });
            }
        }
        coll->Release();
    };

    addFlow(eRender, false);
    addFlow(eCapture, true);
    en->Release();
    return out;
}

void AudioCapture::Shutdown() {
    if (capture) { capture->Release(); capture = nullptr; }
    if (client)  { client->Release();  client  = nullptr; }
    if (mix)     { CoTaskMemFree(mix); mix      = nullptr; }
    if (device)  { device->Release();  device   = nullptr; }
    if (enumerator) { enumerator->Release(); enumerator = nullptr; }
    ready = false;
}

bool AudioCapture::Init() {
    Shutdown();
    HRESULT hr;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                          CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                          (void**)&enumerator);
    if (FAILED(hr) || !enumerator) return false;

    // Fonte escolhida nas Opções (vazio = saída padrão). Se o endpoint salvo
    // não existir mais, cai de volta para a saída padrão.
    if (!gAudioSource.empty()) {
        if (FAILED(enumerator->GetDevice(gAudioSource.c_str(), &device)))
            device = nullptr;
    }
    if (!device) {
        hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        if (FAILED(hr) || !device) { Shutdown(); return false; }
    }

    // Endpoints de render usam loopback; os de captura (entrada) são abertos
    // normalmente, sem a flag de loopback.
    EDataFlow flow = eRender;
    IMMEndpoint* ep = nullptr;
    if (SUCCEEDED(device->QueryInterface(__uuidof(IMMEndpoint), (void**)&ep)) && ep) {
        ep->GetDataFlow(&flow);
        ep->Release();
    }
    bool loopback = (flow == eRender);

    hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                          (void**)&client);
    if (FAILED(hr)) { Shutdown(); return false; }
    hr = client->GetMixFormat(&mix);
    if (FAILED(hr)) { Shutdown(); return false; }

    // Determina o formato: float (padrão) ou PCM 16-bit.
    if (mix->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
        WAVEFORMATEXTENSIBLE* ext = (WAVEFORMATEXTENSIBLE*)mix;
        isFloat = IsEqualGUID(ext->SubFormat, GUID_KSDATAFORMAT_SUBTYPE_IEEE_FLOAT);
    } else {
        isFloat = (mix->wFormatTag == WAVE_FORMAT_IEEE_FLOAT);
    }
    channels = mix->nChannels;

    hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED,
                            loopback ? AUDCLNT_STREAMFLAGS_LOOPBACK : 0,
                            0, 0, mix, nullptr);
    if (FAILED(hr)) { Shutdown(); return false; }
    hr = client->GetService(__uuidof(IAudioCaptureClient), (void**)&capture);
    if (FAILED(hr)) { Shutdown(); return false; }
    hr = client->Start();
    if (FAILED(hr)) { Shutdown(); return false; }

    ready = true;
    return true;
}

// Drena todos os pacotes disponíveis e devolve o pico por canal (0..1).
void AudioCapture::Poll(float& peakL, float& peakR) {
    peakL = peakR = 0.0f;
    if (!ready) {
        // Sem áudio (dispositivo removido, etc.): tenta reinit a cada ~1 s.
        retryAccum += 0.010;
        if (retryAccum >= 1.0) { retryAccum = 0.0; Init(); }
        return;
    }

    for (;;) {
        BYTE* data = nullptr;
        UINT32 frames = 0;
        DWORD flags = 0;
        HRESULT hr = capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
        if (hr == AUDCLNT_S_BUFFER_EMPTY) break;
        if (FAILED(hr)) { Shutdown(); return; }

        if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT) && data) {
            if (isFloat) {
                const float* p = (const float*)data;
                for (UINT32 i = 0; i < frames; ++i) {
                    float l = std::fabs(p[i * channels]);
                    float r = (channels > 1) ? std::fabs(p[i * channels + 1]) : l;
                    if (l > peakL) peakL = l;
                    if (r > peakR) peakR = r;
                }
            } else {
                const int16_t* p = (const int16_t*)data;
                for (UINT32 i = 0; i < frames; ++i) {
                    float l = std::fabs(p[i * channels] / 32768.0f);
                    float r = (channels > 1)
                            ? std::fabs(p[i * channels + 1] / 32768.0f) : l;
                    if (l > peakL) peakL = l;
                    if (r > peakR) peakR = r;
                }
            }
        }
        capture->ReleaseBuffer(frames);
    }
}
