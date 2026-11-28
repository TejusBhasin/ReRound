# ReRound OS

ReRound OS is a circular-screen interface project for the FiiO SNOWSKY Disc, based on [diskOS](https://github.com/TejusBhasin/diskOS). It keeps the Disc-specific player, audio controls, five main destinations, settings, library, and recovery-aware installer from its base while applying a charcoal-and-electric-blue default appearance.

> **Device safety:** This repository is not a verified ready-to-flash release. Use only the official FiiO firmware for your exact Disc version and the included installer. Do not flash a binary from an unverified build. Read [the installation and recovery guide](docs/INSTALL.md) and [hardware notes](docs/HARDWARE.md) first. Compatibility of ReRound-specific changes must be built and checked against the device before claiming they work.

## Make a personal clone configuration

Each person can configure an optional 1–6 digit lock PIN and owner contact card on their own private clone before building. The PIN is never placed in tracked source: the setup tool converts it to a salted PBKDF2-HMAC-SHA256 hash in an ignored local header. Owner details are compiled into the personal build and appear on the red information button on the lock screen. Anyone who can inspect or copy that build may see those owner details, so only include information you are comfortable displaying publicly on the device.

1. Keep your clone private while adding personal details.
2. Run `python3 tools/configure-reround.py --init`.
3. Edit the ignored file `config/device.local.json`: set `pin` to 1–6 digits, set owner fields you want shown, and choose `lockTimeoutIndex` (0 = off; 1–8 = 15 seconds through 30 minutes).
4. Run `python3 tools/configure-reround.py` to generate `ui/reround_config.local.h`.
5. Build your UI and supply that UI to the installer as described below.

`config/device.local.json`, `ui/reround_config.local.h`, and generated build outputs are ignored by Git. Do not force-add them, commit personal data, or publish a personal binary. Keep an offline recovery path before flashing. If you share a clone, remove your local configuration and rebuild without it first.

## Build and install

The project has two build stages: the native UI cross-build and the host installer build from the Disc's own official firmware ZIP. The cross-build also needs the pinned cross toolchain, helper compiler, FreeType/HarfBuzz inputs, FFmpeg headers, and extracted matching stock sysroot described in [`ui/README.md`](ui/README.md). Example after the required toolchain/dependencies are installed:

```sh
make -C ui mq_ui
```

The installer documentation describes how to provide a custom UI with `--ui PATH`, select the matching official firmware ZIP, verify it, enter mask-ROM mode, and restore stock. Follow it exactly; the installer intentionally refuses mismatched or unverified device images. Never disconnect during a flash. Keep the computer awake, and follow the documented recovery wait if the result is uncertain.

## Search and queue notes

Search supports partial matches across indexed song metadata, genres, file names/paths, audiobooks, and saved playlist names, with a cycling sort control. Local Up Next supports jumping to a track; live local queue add/remove/reorder is not implemented because the stock-player mutation path has not been verified.

## Project implementation and verification notes

See [ReRound implementation notes](docs/REROUND.md) for inherited features, scope limits, and build requirements.

## Existing project documentation

- [Installation, flashing, and recovery](docs/INSTALL.md)
- [Hardware facts and verification](docs/HARDWARE.md)
- [Feature tour](docs/TOUR.md)
- [Privacy](docs/PRIVACY.md)
- [License and notices](NOTICE.md)

ReRound OS retains the upstream GPL-3.0-or-later license and notices. FiiO firmware and generated device images are not included in this repository.
