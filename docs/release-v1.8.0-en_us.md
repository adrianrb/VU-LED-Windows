## VU LED Meter 1.8.0

**English** · [Português](release-v1.8.0-pt_br.md)

Adds **Hide on mouse hover** with a smooth **200 ms** transparency transition.

### Changes

- New option **Hide on mouse hover** (below **Always on top** in the Options
  window): while the pointer is over the meter, the window fades to fully
  transparent; when the pointer leaves, it fades back in.
- The transition is animated over 200 ms (ease-in-out, 0% ↔ 100% transparency)
  on the existing 10 ms timer.
- Works in both display modes: with background transparency off it fades the
  whole window via `SetLayeredWindowAttributes` (the normal title bar frame is
  preserved); with background transparency on, the per-pixel layered renderer
  applies the fade to LEDs, text and background together.
- Preference persisted as `HideOnHover` in `VULed.ini` (default `0`).
- Documentation reorganized in English (`docs/en_us.md`) and Portuguese
  (`docs/pt_br.md`).

### Download

- **VULed.exe** (Windows 10/11, 64 bits) — attached below.
- SHA-256: `71d10d4c29930988d91b0eae1d05b95b1e0510a3f64fd0a544d921af03b0338c`

The executable is not digitally signed; on first run SmartScreen may ask
**More info → Run anyway**.

### Notes

- WASAPI loopback only delivers data while audio is playing on the default
  device; with silence the bars stay at zero (expected behavior).
- Without a title bar, the tray icon is the guaranteed way to open the menu.
- Full documentation: [README](https://github.com/adrianrb/VU-LED-Windows#readme)
  · [English](https://github.com/adrianrb/VU-LED-Windows/blob/main/docs/en_us.md).
