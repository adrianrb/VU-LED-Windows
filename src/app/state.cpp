#include "app/state.h"

float gHoldL = 0.0f, gHoldR = 0.0f;          // níveis com decaimento
float gPeakL = 0.0f, gPeakR = 0.0f;          // pico com hold
int   gPeakHoldL = 0, gPeakHoldR = 0;

int      gLayout   = 0;                       // 0 = horizontal, 1 = vertical
bool     gTitleBar = true;
COLORREF gLedOn    = RGB(0, 230, 255);
bool     gShowPeak = false;
int      gScheme   = 0;
int      gBgTrans  = 0;
bool     gTopmost  = true;
bool     gHideOnHover = false;
bool     gStartup  = false;
std::wstring gAudioSource;          // vazio = "Saída padrão"
int      gWinAlpha = 255;

HWND gMain = nullptr, gOpts = nullptr;
