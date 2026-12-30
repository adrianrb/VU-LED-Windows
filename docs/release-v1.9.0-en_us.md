## VU LED Meter 1.9.0

**English** · [Português](release-v1.9.0-pt_br.md)

Adds an **Audio source** selector to the Options window: capture from the
default output (loopback) or from any active Windows output/input endpoint.

### Changes

- New **Audio source** combobox as the first option in the Options window:
  - **Default output** (default) — WASAPI loopback of the default playback
    device.
  - **Output: &lt;name&gt;** — loopback of a specific playback device.
  - **Input: &lt;name&gt;** — capture from a microphone/input device.
- Changing the selection resets and restarts the capture client immediately on
  the chosen endpoint.
- The choice is persisted as `AudioSource` in `VULed.ini` (endpoint ID; empty
  = default output). If the saved endpoint is no longer available, capture
  falls back to the default output.
- The Options window layout was adjusted for the new control.
- Documentation updated in Portuguese and English (`README.md`,
  `docs/pt_br.md`, `docs/en_us.md`).

### Download

- **VULed.exe** (Windows 10/11, 64 bits) — attached below.
- SHA-256: `f4ca1877c38ca8539167db5be1b2aabac945a5a152a478e6df3a97cf9370b41f`

The executable is not digitally signed; on first run SmartScreen may ask
**More info → Run anyway**.

### Notes

- WASAPI loopback only delivers data while audio is playing on the selected
  output device; with silence the bars stay at zero (expected behavior).
- Input devices capture live audio, so the bars react to microphone/line-in
  levels.
- Full documentation: [README](https://github.com/adrianrb/VU-LED-Windows#readme)
  · [English](https://github.com/adrianrb/VU-LED-Windows/blob/main/docs/en_us.md).
