# Implementation plan

## What is known
The GitHub repository was empty at the time work began. It contained no firmware, SDK, device documentation, build system, display dimensions, control mapping, audio stack, flashing tool, or recovery procedure. The implementation in this repo is therefore a browser UI prototype and safe configuration example. There is no evidence that it can run on the physical disc.

## Phase 1 — Browser design preview (included)
- Circular display framing with inset content and five preserved navigation sections.
- Dark-first palette with electric-blue accent and light/dark toggle.
- Dashboard and compact Now Playing card.
- Library categories, A–Z entry point, paged keyboard illustration, Enter-triggered search state and partial-match sample results.
- Now Playing screen with queue/reorder affordance.
- Quick controls, redesigned settings list, touch swipe affordance.
- Lock screen visual with owner information button.
- Clone-local example config and git-ignore rule for private local config.

These screens are demonstrative. The prototype's PIN keypad does not verify a PIN, and browser settings are not persisted or connected to a player.

## Phase 2 — Collect platform evidence
Before firmware implementation, identify:
- Exact hardware model/revision and display resolution, usable circular diameter, touch digitizer and orientation.
- Original OS/firmware source, license, build toolchain and all current screens/features.
- Physical buttons, gesture APIs, sleep/wake events and input debouncing behavior.
- Audio decoder, file formats, library database/indexing and supported playback controls.
- Battery/power APIs and stock power use for a baseline.
- Bootloader, flashing protocol, signing constraints, recovery/restore path, and update mechanism.

Record links and tested facts in `docs/HARDWARE.md`. No feature should be described as supported until demonstrated on the device.

## Phase 3 — Port UI and preserve functions
Build for the verified runtime. Inventory every original function before replacing screens. Implement circular safe areas and verify all text/control bounds on a circular viewport. Preserve original five sections and functions while adding dashboard customization, A–Z category selection, large multi-page QWERTY, Enter-triggered cross-category/file partial search, sorting, queue manipulation, playback modes, quick settings, theme customization, and scrollable settings.

## Phase 4 — Local device personalization and security
Use `config/device.example.json` as a schema starting point. Keep `config/device.json` untracked and local. Once supported by the target runtime:
- Validate an optional 1–6 digit PIN and timeout choices.
- Store a derived credential using platform-supported secure storage; never bake the actual PIN into published source.
- Apply lock-on-timeout and lock-screen behavior.
- Render only owner information the installer chose to include, with empty safe defaults.
- Document that owner contact info becomes public if committed to a public repo.
- Ensure the red information button is reachable from the locked screen without revealing the PIN.
The static prototype is not security software.

## Phase 5 — Hardware integration and validation
Integrate supported player APIs, queue reordering, supported codecs, continue-playback-in-sleep, wake-to-Now-Playing, touch and physical controls, low-power behavior, manual update flow and computer-based restore. Test on the exact device:
- No clipping at all screen edges, fonts and system scaling.
- Every original function plus new flows.
- Playback, resume, screen-off behavior, wake, and button/touch mapping.
- Battery drain against stock baseline.
- Update interruption handling and recovery/restore from a computer.

## Release gate
Only publish a firmware image and installation instructions after the build is reproducible, device model compatibility is confirmed, data-loss/recovery steps are verified, and all supported claims have physical-device test evidence.
