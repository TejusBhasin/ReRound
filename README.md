# ReRound OS

A circular-screen custom interface concept for SNOWSKY Disc. This repository currently contains a browser prototype and setup guide. It is not verified firmware and does not install onto hardware.

## Preview

Open `prototype/index.html` in a modern browser. No build tools are required. The prototype demonstrates a circular-safe UI, five main sections, swipe-style quick menu, theme toggle, library search, now playing, and configurable lock screen with owner info.

## Personal device setup

Copy `config/device.example.json` to `config/device.json` in your own clone and edit it before building. `device.json` is intentionally git-ignored. Never commit a real unlock PIN or private contact details. The example file uses placeholders only. PIN configuration is local customization and the present browser prototype is not a secure lock; it does not store or enforce a PIN.

Configure a 1–6 digit PIN and timeout in your local device configuration. The lock screen's red information button can show the owner fields you choose. Avoid publishing phone numbers or other personal information in a public clone.

## Current status and hardware support

No device firmware, SDK, hardware documentation, or build environment was present when this repository was inspected. The project therefore cannot yet provide a flashable image or promise compatibility, playback behavior, battery life, screen-off playback, wake behavior, buttons, updates, or restore. Verify the exact SNOWSKY Disc hardware, display dimensions/touch behavior, existing firmware functions, audio stack, and supported boot/flash/restore path before implementing those hardware-dependent features.

## Planned implementation

1. Identify and document device model/revision, screen geometry, input controls, audio hardware, boot chain, and recovery method.
2. Obtain the existing firmware/source and toolchain; inventory every original screen and function before changes.
3. Implement the UI in the supported runtime: five sections, circular clipping-safe layouts, dashboard, A–Z picker, paged QWERTY, Enter-triggered partial search, result sorting, queue controls, quick settings, and redesigned settings.
4. Add theme persistence and clone-local device configuration; implement lock PIN storage safely on-device, timeout policy, owner info screen, and lock interactions only after the target runtime supports them.
5. Integrate player controls, background playback, screen-off behavior, wake-to-player, button/touch mapping, power-saving behavior, manual updates and computer-based recovery using documented device APIs.
6. Build, test in emulator and on hardware, verify round-screen clipping, audio/power behavior, update and recovery paths, and publish reproducible installation instructions only after compatibility is confirmed.

## Repository layout

- `prototype/` — interactive browser-only design prototype.
- `config/device.example.json` — safe placeholder template for clone-local settings.
- `docs/IMPLEMENTATION_PLAN.md` — evidence needed and phased implementation details.

This project is not affiliated with or endorsed by the device manufacturer.
