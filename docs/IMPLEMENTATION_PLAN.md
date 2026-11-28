# ReRound implementation status

ReRound is a working source branch based on the SNOWSKY Disc's diskOS project. It contains the native LVGL interface and the diskOS installer, firmware checks, and stock restore flow. It is not a verified flash release: the UI build has not completed in this workspace, and ReRound-specific changes have not been exercised on a Disc.

## Available in source

- The five main destinations and inherited diskOS library, audio controls, settings, player interfaces, and recovery-aware installer.
- Dark and light appearance, theme presets, a custom theme system, and a Hue/Saturation/Brightness accent picker. Fixed accent choices apply across themes.
- Keyboard search with Enter-triggered partial matching and sorting, plus A–Z jumps in alphabetical library views.
- Optional per-clone 1–6 digit screen PIN and owner information, configured from ignored local files before building. The PIN is stored as a salted PBKDF2-derived hash; owner text is included in the local binary. This lock does not encrypt data or prevent reflashing.
- Local Up Next view with track jumping. Local active-queue reordering and saved-playlist reordering are not available.

See the [feature tour](TOUR.md) for UI use, the [project notes](REROUND.md) for verification limits, and the [installation guide](INSTALL.md) for flashing and restore steps.

## Build status and release gate

`make -C ui mq_ui` was attempted but stopped before compilation because the required FFmpeg 4.2.2 header archive is missing. A successful firmware build, exact-version checks against the Disc, circular-screen review, playback and control checks, and recovery/restore validation are still required before calling this flash-ready. See [`ui/README.md`](../ui/README.md) for the complete toolchain and stock sysroot requirements, and [`HARDWARE.md`](HARDWARE.md) for platform facts and limits.

## Clone-local configuration

Follow the root [README](../README.md) to generate an ignored personal configuration. Before sharing a clone, remove both `config/device.local.json` and the generated `ui/reround_config.local.h`, then rebuild without owner data.
