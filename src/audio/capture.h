// Captura WASAPI (loopback de saída ou dispositivo de entrada selecionado).
// A cada tick drena os pacotes disponíveis e devolve o pico por canal (0..1).
#pragma once
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <mmreg.h>
#include <string>
#include <vector>

// Item da lista de fontes de áudio exibida nas Opções.
struct AudioSourceInfo {
    std::wstring id;        // ID do endpoint (vazio = "Saída padrão")
    std::wstring name;      // rótulo exibido no combobox
    bool isCapture = false; // true = dispositivo de entrada (microfone)
    bool isDefault = false; // true = "Saída padrão" (endpoint de render padrão)
};

// Lista "Saída padrão" + todos os endpoints ativos de render e captura.
std::vector<AudioSourceInfo> EnumAudioSources();

struct AudioCapture {
    IMMDeviceEnumerator* enumerator = nullptr;
    IMMDevice*           device     = nullptr;
    IAudioClient*        client     = nullptr;
    IAudioCaptureClient* capture    = nullptr;
    WAVEFORMATEX*        mix        = nullptr;
    bool  isFloat = true;
    int   channels = 0;
    bool  ready = false;
    double retryAccum = 0.0;

    void Shutdown();
    bool Init();
    void Poll(float& peakL, float& peakR);
};

extern AudioCapture gAudio;
