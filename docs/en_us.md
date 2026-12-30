<p align="center">
  <img src="../icon128x128.png" width="112" alt="VU LED Meter icon">
</p>

<h1 align="center">VU LED Meter</h1>

<p align="center">
  LED stereo audio level meter (L/R) for Windows — reads the <strong>default output</strong> via WASAPI loopback.
</p>

<p align="center">
  <img alt="Windows 10/11" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?logo=windows&logoColor=white">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="Win32" src="https://img.shields.io/badge/API-Win32%20%2B%20GDI%20%2B%20WASAPI-4B5563">
  <img alt="No dependencies" src="https://img.shields.io/badge/dependencies-none-2EA043">
  <img alt="Version" src="https://img.shields.io/badge/version-1.9.0-blue">
  <a href="https://github.com/adrianrb/VU-LED-Windows/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/adrianrb/VU-LED-Windows?label=release&color=2EA043"></a>
</p>

---

A compact native VU meter for Windows: LED bars for the left and right
channels, capturing the audio playing on the default output device, peak hold,
background transparency, vertical mode, hide on hover and a tray icon. It is a
single portable `.exe`, written in pure C++ (Win32/GDI/WASAPI), with no
installer and no external libraries.

> **Important:** WASAPI loopback only delivers data when audio is playing.
> With silence (or nothing playing), the bars stay at zero — that is expected
> behavior, not a bug.

<p align="center">
  <img src="screenshots/transparency.png" width="600" alt="VU LED Meter with a semi-transparent background over a gradient"><br>
  <sub>Background transparency (example over a gradient)</sub>
</p>

## Contents

- [Features](#features)
- [Screenshots](#screenshots)
- [Download and running](#download-and-running)
- [Usage](#usage)
- [Options window](#options-window)
- [Preferences (VULed.ini)](#preferences-vuledini)
- [Building](#building)
- [Project structure](#project-structure)
- [Technical details](#technical-details)
- [Troubleshooting](#troubleshooting)
- [Versioning](#versioning)
- [Credits and license](#credits-and-license)

## Features

- **Selectable audio source**: "Default output" (loopback of the default
  playback device, factory default) or any active Windows output/input
  (loopback of another output or microphone/input).
- **26 LEDs per channel**, **−60 dB to 0 dB** scale, instant attack and smooth
  decay (classic VU style).
- **Peak hold**: the LED at the peak position stays lit for ~0.7 s and then
  falls along with the level.
- **Horizontal or vertical**, with size presets from **25% to 400%**.
- **Color scheme**: single configurable color or **bands** (green → yellow →
  red).
- **Background transparency** from 0% to 100%, adjustable in real time. LEDs,
  text and peak remain opaque.
- **Hide on mouse hover**: when the pointer is over the window it fades to
  fully transparent and fades back in when the pointer leaves (200 ms smooth
  transition).
- **Always on top** and **Start with Windows** (optional).
- **Taskbar follows the title bar**: with a frame the app appears normally; without
  a frame (or with transparency) it disappears from the taskbar.
- **Tray icon** and single instance.
- **Persistent preferences** in `VULed.ini`, next to the executable.
- **No dependencies**: a static ~1.2 MB `.exe`, using only Windows APIs.

## Screenshots

<p align="center">
  <img src="screenshots/main-horizontal.png" width="616" alt="Horizontal VU LED Meter window with green, yellow and red LEDs"><br>
  <sub>Horizontal, band scheme, with title bar</sub>
</p>

| Vertical | Options |
| :---: | :---: |
| <img src="screenshots/main-vertical.png" width="150" alt="Vertical VU LED Meter mode in cyan"> | <img src="screenshots/options.png" width="476" alt="VU LED Meter Options window"> |
| <sub>Vertical mode, simple scheme</sub> | <sub>Options window</sub> |

<sub>The screenshots use sample levels to keep the bars stable; in normal
operation the app reads the real audio from the default device.</sub>

## Download and running

1. Download `VULed.exe` from the
   [releases page](https://github.com/adrianrb/VU-LED-Windows/releases/latest)
   ([direct download](https://github.com/adrianrb/VU-LED-Windows/releases/latest/download/VULed.exe)).
2. Put it in a folder with write permission (for example,
   `C:\Users\<you>\VULed\`) — the app writes `VULed.ini` next to the executable.
3. Run it. The first time, Windows SmartScreen may warn that the file is from
   an unknown developer (the `.exe` is not digitally signed):
   click **More info → Run anyway**.

Requirements: **Windows 10 or 11, 64-bit**. No runtime, Visual C++ or anything
else needs to be installed.

## Usage

| Action | Result |
| --- | --- |
| Right-click the window | Opens the menu: `Options...`, `Size:`, `About...`, `Exit` |
| Left-click the tray icon | Opens the same menu |
| Double-click the window | Shows/hides the title bar and, along with it, the taskbar button |
| Drag the window without a title bar | Moves the window (the app does manual dragging) |
| `Alt+F4` | Closes the app (also works without a frame) |

The **Size:** menu applies scale presets (25%, 50%, 75%, 100%, 125%, 150%,
200%, 300% and 400%) keeping the top-left corner. The window can also be
freely resized from the corner, with a dynamic minimum size.

Opening the app again does not create a second window: the existing instance is
brought to the front. The tray icon is restored automatically if Explorer
restarts. On Windows 11, new icons may appear in "show hidden icons" — use the
taskbar settings to pin it.

## Options window

Open via **right-click → Options...**.

| Control | Description |
| --- | --- |
| **Audio source** | Combobox with "Default output" (default) and all active Windows output (loopback) and input endpoints. Changing it resets the capture driver and restarts it on the chosen source. |
| **Show title bar** | Toggles the system frame and the taskbar button. Disabled while background transparency is active (the two modes do not coexist). |
| **Switch to Vertical/Horizontal** | Flips the layout and swaps width ↔ height to preserve the meter area. |
| **Show peak** | Turns the peak-hold LED on/off. |
| **Always on top** | Keeps the window above others (on by default). |
| **Hide on mouse hover** | When the cursor is over the window, it fades until invisible and reappears when the cursor leaves (200 ms transition). |
| **Start with Windows** | Creates/removes the `VULedMeter` value under `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`. |
| **Color scheme** | `Simple` uses a single color; `Green/Yellow/Red` colors by position (yellow from 70%, red from 85%). |
| **Choose LED color...** | Opens the Windows color picker (available in the simple scheme). |
| **Background transparency** | Vertical slider from 0% (bottom) to 100% (top), applied in real time. Only the background becomes transparent. |
| **Save** | Writes the preferences to `VULed.ini`. |

Preferences are also saved automatically when closing the app and on some
immediate actions (toggling the title bar, releasing the transparency slider and
checking/unchecking "Start with Windows").

> **Transparency and title bar:** with transparency above 0% the window
> becomes a layered window (`WS_EX_LAYERED` + `UpdateLayeredWindow`) and
> does not draw the system frame. If you request the title bar (via the
> Options window or double-click), transparency is turned off so the frame
> returns. Turning it back on only requires dragging the slider again. Since there is
> no title bar, in this mode the app also does not appear on the taskbar or in
> Alt+Tab; the tray icon remains available.

## Preferences (VULed.ini)

The file is created next to the `.exe`, under the `[VU]` section:

```ini
[VU]
X=100
Y=100
W=300
H=75
Color=16770560
Style=H
Title=1
Peak=1
Scheme=0
Trans=0
Topmost=1
HideOnHover=0
Startup=0
AudioSource=
Scale=100
```

| Key | Values | Description |
| --- | --- | --- |
| `X`, `Y` | pixels | Window position. |
| `W`, `H` | pixels | Window size. |
| `Color` | decimal `COLORREF` | LED color in the simple scheme (default: cyan `RGB(0, 230, 255)`). |
| `Style` | `H` / `V` | Horizontal or vertical layout. |
| `Title` | `0` / `1` | Title bar. |
| `Peak` | `0` / `1` | Peak LED with hold. |
| `Scheme` | `0` / `1` | `0` = single color; `1` = green/yellow/red bands. |
| `Trans` | `0`..`100` | Background transparency, in %. |
| `Topmost` | `0` / `1` | Always on top. |
| `HideOnHover` | `0` / `1` | Hide on mouse hover (200 ms fade). |
| `Startup` | `0` / `1` | Start with Windows. |
| `AudioSource` | Endpoint ID | Source chosen in "Audio source" (empty = system default output). |
| `Scale` | `25`..`400` | Scale chosen in the Size menu. |

`W`/`H` take priority over `Scale` when loading (resizing already results in the
saved size); `Scale` is only applied when `W`/`H` do not exist.

## Building

The official build uses **cross-compilation with MinGW-w64 from Linux
(WSL)** and produces a static Windows x64 binary.

### Requirements

```sh
sudo apt install make g++-mingw-w64-x86-64
```

### Build

```sh
make          # compiles src/**/*.cpp + src/res/app.rc -> output/VULed.exe
make clean    # deletes only build/ temporary files, preserves output/
```

The `Makefile` also checks whether `version.txt` and `src/app/version.h` are in
sync and **aborts the build** if they differ.

> The `-static` flag is mandatory. Without it the `.exe` would depend on
> `libstdc++-6.dll`, `libgcc_s_seh-1.dll` and `libwinpthread-1.dll`, which do
> not exist on a standard Windows installation.

To check that the executable only depends on system DLLs:

```sh
x86_64-w64-mingw32-objdump -p output/VULed.exe | grep "DLL Name"
```

Manual build (equivalent to `make`, useful for understanding the steps):

```sh
mkdir -p build
for f in $(find src -name '*.cpp'); do
  o="build/${f#src/}"; o="${o%.cpp}.o"
  mkdir -p "$(dirname "$o")"
  x86_64-w64-mingw32-g++ -O2 -std=c++17 -Wall -municode -mwindows -I src \
    -c "$f" -o "$o"
done
x86_64-w64-mingw32-windres -I src/res -O coff -o build/app.res src/res/app.rc
x86_64-w64-mingw32-g++ -static -municode -mwindows -o output/VULed.exe \
  $(find build -name '*.o') build/app.res \
  -lole32 -luuid -lgdi32 -luser32 -lcomdlg32 -lcomctl32 -ladvapi32 -lshell32
```

The icon (`src/res/app.ico`, with 16/24/32/48/64/128 px) is embedded in the
executable by `windres`; Explorer and the taskbar read the ICON resource, not
the `.ico` file.

## Project structure

Sources are organized by responsibility, with includes relative to
`src/` (the build passes `-I src`):

```text
src/
├── main.cpp                  # wWinMain: single instance, icons, classes, message loop
├── app/
│   ├── ids.h                 # constants, command/control IDs, class names
│   ├── state.{h,cpp}         # shared state (in-memory preferences, levels, handles)
│   ├── version.h             # version shown in "About..."
│   └── config.{h,cpp}        # VULed.ini (load/save) and registry autostart
├── audio/
│   └── capture.{h,cpp}       # WASAPI loopback capture from the default device
├── gfx/
│   └── render.{h,cpp}        # LEDs, labels, peak and layered mode (transparency/fade)
├── ui/
│   ├── main_window.{h,cpp}   # main window: timer, painting, dragging, actions
│   ├── options_window.{h,cpp}# "Options..." window (controls created in code, no .rc)
│   ├── menu.{h,cpp}          # context menu (window and tray)
│   └── tray.{h,cpp}          # tray icon (Shell_NotifyIcon)
└── res/
    ├── app.rc                # icon resource
    ├── app.ico               # icon in 6 sizes
    └── resource.h            # IDI_APP
```

Also part of the repository:

- `output/VULed.exe` — compiled portable binary.
- `output/VULed.ini` — persisted preferences (generated at runtime).
- `version.txt` — source of truth for the version.
- `AGENTS.md` — code conventions and maintenance details.
- `docs/en_us.md` and `docs/pt_br.md` — full documentation in English and Portuguese.
- `docs/screenshots/` — screenshots used in the documentation.

## Technical details

- **Capture:** `IMMDeviceEnumerator` lists active render and capture endpoints;
  the chosen source is opened via `GetDevice` (or the default render device via
  `GetDefaultAudioEndpoint` when the selection is "Default output"/empty).
  Render endpoints use `AUDCLNT_STREAMFLAGS_LOOPBACK` (what the output is
  playing); capture endpoints are opened without loopback. `IAudioClient` in
  shared mode → `IAudioCaptureClient`. 32-bit float and 16-bit PCM formats are
  supported; with more than two channels, the first two are used. For mono
  files, the same level feeds L and R. Changing the source in Options calls
  `Shutdown()` + `Init()` immediately; if the saved endpoint disappears,
  capture falls back to the default output.
- **Refresh rate:** 10 ms `SetTimer`. In practice the Windows scheduler delivers
  close to 15.6 ms with default granularity — enough for the visual response.
- **Scale and decay:** the buffer peak is converted to dB and mapped linearly
  from −60 dB to 0 dB across 26 LEDs. Attack is instant and decay is
  multiplicative per tick (`RELEASE = 0.97`, about −17 dB/s).
- **Peak:** follows the displayed level (not the raw buffer peak, which with
  compressed music would stick to the top), holds for ~0.7 s
  (`PEAK_HOLD_TICKS`) and falls by `0.95` per tick until it reaches the bar.
- **Drawing:** pure GDI with double buffering (`WM_PAINT` draws into a memory DC
  and does a single `BitBlt`). The timer only invalidates when something changes
  to avoid continuous repaints and flicker.
- **Transparency:** 32-bit DIB + `GdiFlush()` + `UpdateLayeredWindow` with
  per-pixel alpha. The background receives the requested alpha (minimum 1, so
  the window remains clickable/draggable); LEDs and text remain opaque.
- **Hide on hover:** with background transparency off, the window uses
  `WS_EX_LAYERED` + `SetLayeredWindowAttributes` to fade the whole window,
  keeping the normal frame. With transparency on, `RenderLayered` multiplies
  the alphas by the animated opacity and premultiplies RGB. The 200 ms fade
  runs on the 10 ms timer with ease-in-out; a minimum alpha of 1 prevents the
  window from becoming click-through and flickering while hovered.
- **Taskbar:** the extended style follows the effective frame —
  `WS_EX_APPWINDOW` with the title bar and `WS_EX_TOOLWINDOW` without it. The
  switch is applied with `SWP_FRAMECHANGED` and `ITaskbarList::AddTab/DeleteTab`,
  which updates the button immediately even when leaving transparent mode.
  Because `WS_EX_TOOLWINDOW` also removes the window from Alt+Tab, the tray
  icon is the guaranteed access in that state.
- **Audio recovery:** if the default device is removed/changed
  (`AUDCLNT_E_DEVICE_INVALIDATED`), capture is stopped and restarted
  automatically about every 1 s.
- **Persistence:** `GetPrivateProfileStringW`/`WritePrivateProfileStringW`
  on the `VULed.ini` next to the `.exe`; autostart via `HKCU\...\Run`.
- **Static build:** `-static` ensures that only system DLLs appear in the
  import table (`kernel32`, `user32`, `gdi32`, `ole32`, `comdlg32`,
  `comctl32`, `advapi32`, `shell32`, `msvcrt`).

## Troubleshooting

**The bars are always at zero.**
Check that audio is playing and that the default output device is the right
one. Loopback only receives data during playback. Muting the device does **not**
silence loopback: the tap happens before the volume/mute control.

**Preferences are not saved.**
The app writes `VULed.ini` in the same folder as the executable. If it is in
`C:\Program Files` or another protected folder, move it to a folder with write
permission.

**Windows warns that the application is not recognized.**
The `.exe` is not digitally signed. Use "More info → Run anyway" or build the
binary yourself.

**The icon does not appear in the tray on Windows 11.**
New icons may end up in the hidden icons menu. Pin it in the taskbar settings;
there is no way to force this in code.

**I want to undo "Start with Windows".**
Uncheck the option in the Options window or delete the `VULedMeter` value under
`HKCU\Software\Microsoft\Windows\CurrentVersion\Run` in Registry Editor.

**The window disappears when I move the mouse over it.**
This is the **Hide on mouse hover** option. Uncheck it in the Options window
(or set `HideOnHover=0` in `VULed.ini`).

## Versioning

The current version is **1.9.0**. The project uses simple semantic versioning:

- `Z` (patch): fixes and changes that change the binary.
- `Y` (minor): new behaviors, such as menu items or features.
- `X` (major): large/incompatible changes.

`version.txt` is the source of truth and `src/app/version.h` is the compiled
value (shown in **About...**). Both must match, or the build fails.

## Credits and license

Developed by **Adrian Barbosa** — [adrian.barbosa@gmail.com](mailto:adrian.barbosa@gmail.com).

© 2026 Adrian Barbosa. **Copyleft**: keep the credits and preserve the same
freedom in derivative versions. Contact the author for commercial use or
licensing questions.

---

If this project was useful, leave a star ⭐ on the repository.
