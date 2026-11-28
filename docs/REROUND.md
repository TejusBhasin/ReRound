# ReRound OS project notes

ReRound OS is a customized diskOS source tree for the FiiO SNOWSKY Disc. The implementation preserves the base's official-firmware installer, validation gates, rootfs construction, and stock restore flow. ReRound UI changes remain subject to a native build and device verification; do not treat this source checkout as a tested release image.

## Private lock and owner card

Each clone can add an optional 1–6 digit PIN and owner card without committing either. Use the instructions in the repository README. The generator stores only a salted PBKDF2-HMAC-SHA256 PIN hash in an ignored local header. The generated device binary still contains owner-card text, since the device must display it; do not publish that build if the details should stay private. The lock is a convenience screen lock, not encryption or protection against someone who can replace/reflash the device software.

The lock asks for the configured PIN on startup and after the configured idle period. It also offers a Lock Now action in Settings > Device > Security. The red owner-info button shows only the fields filled by the clone owner. The idle timeout choices are Off, 15 seconds, 30 seconds, 1 minute, 2 minutes, 5 minutes, 10 minutes, 15 minutes, and 30 minutes.
Local Up Next currently lets you jump to an upcoming row. AirPlay supports reorder/remove. Local add/remove/reorder still needs a verified stock-player queue mutation path; writing the player-owned queue database directly is intentionally avoided because it could desynchronize playback.

## What this project inherits

The base source includes five primary destinations, Library and Browse Files, alphabetical browsing, on-screen search, Now Playing, queue/playlist features, custom theme options, quick settings, playback controls, power settings, and manual firmware installation/recovery. Feature details and limits are in [the diskOS feature tour](TOUR.md), [installation guide](INSTALL.md), and [hardware notes](HARDWARE.md). For example, current search documentation describes indexed song, artist, and album metadata; do not assume it searches arbitrary file contents.

## Build and verification

The UI build depends on the pinned MIPS32r2 FP64 NaN2008 cross-toolchain, HarfBuzz/FreeType build inputs, FFmpeg 4.2.2 headers, and an extracted stock V2.57 sysroot. Follow [`ui/README.md`](../ui/README.md), including the official stock-library inputs. The standard target is `make -C ui mq_ui`. A build was attempted in this workspace but stopped before compilation because the required FFmpeg header archive was missing. Use the installer only with the exact official firmware version currently on your Disc, and retain its stock backup and documented recovery path. Hardware compatibility for ReRound-specific UI changes remains unverified until the UI builds and is exercised on a real Disc.
