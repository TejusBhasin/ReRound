# Setting up ReRound OS

This guide is for first-time users. It explains how to get the source, set your optional lock screen details, prepare a build, and return to the original SNOWSKY Disc software.

> [!CAUTION]
> **This source branch is not ready to flash.** The ReRound UI build has not completed in this workspace, and it has not been checked on a real Disc. Do not flash a binary from this branch until it has built successfully and been tested on the exact device and firmware version. The instructions below explain the workflow; they do not certify this build as safe or compatible.

## Before you start

- Read the [installation and recovery guide](docs/INSTALL.md) and keep it available while working.
- Keep a separate copy of important music and the installer’s saved stock image.
- Use only the official FiiO firmware that matches the version already installed on your Disc. Selecting a different version does not upgrade the Disc’s kernel and recovery system.
- Use a reliable USB data cable and a computer that can stay awake. Do not disconnect the cable during a flash.
- Never use a development image or development installer for ordinary use. If the installer asks you to bypass a firmware check, stop; do not bypass it.
- Do not delete the installer’s saved stock image or state folder until you have restored stock and confirmed the Disc works.

## 1. Get the project

The current source work is on the [`reround/implementation` branch](https://github.com/TejusBhasin/ReRound/tree/reround/implementation).

You can use GitHub’s **Code → Download ZIP** button after selecting that branch. Or, if Git is installed, open a terminal and run:

```sh
git clone https://github.com/TejusBhasin/ReRound.git
cd ReRound
git switch reround/implementation
```

Keep your personal copy private while setting up owner information. The repository’s [main README](README.md) has project links, and the [feature tour](docs/TOUR.md) explains the interface.

## 2. Optional: set up your PIN and owner card

Skip this section if you do not want a PIN or owner card. The blank example disables the PIN and contains no personal details.

From the project folder, run:

```sh
python3 tools/configure-reround.py --init
```

Open `config/device.local.json` in a text editor. Set `pin` to 1–6 digits, or leave it blank to disable the lock. Fill only the owner-card fields you want to appear: `name`, `phone`, `email`, `extraLabel`, `extraValue`, and `message`. Choose `lockTimeoutIndex`:

| Value | Time before the lock appears |
|---:|---|
| 0 | Off |
| 1 | 15 seconds |
| 2 | 30 seconds |
| 3 | 1 minute |
| 4 | 2 minutes |
| 5 | 5 minutes |
| 6 | 10 minutes |
| 7 | 15 minutes |
| 8 | 30 minutes |

Then generate the local build settings:

```sh
python3 tools/configure-reround.py
```

The actual PIN is converted to a salted hash. Owner-card text is included in the built UI so the Disc can display it; anyone who can inspect that binary can read those details. Use only contact information you are comfortable showing on the lock screen, and do not commit either local file. The lock is a convenience feature, not data encryption or protection against someone reflashing the Disc.

To share your source folder later, first remove **both** `config/device.local.json` and `ui/reround_config.local.h`, then rebuild without your details. Removing only the JSON leaves the generated header behind.

## 3. Build the UI

The build needs the pinned MIPS cross-compiler, HarfBuzz and FreeType inputs, FFmpeg 4.2.2 headers, and an extracted stock V2.57 system library folder. Follow [`ui/README.md`](ui/README.md) for exact setup instructions. This is a separate build from the desktop installer.

After installing those requirements, run:

```sh
make -C ui mq_ui
```

The result should be `ui/mq_ui`. In this workspace the build stops before compiling because the FFmpeg 4.2.2 header archive is missing. Do not continue to flashing unless your own build finishes successfully and the binary has passed device checks.

## 4. Prepare the desktop installer

The installer builds a full image from an official FiiO firmware ZIP. It also saves a stock system image for later restore. Set it up from the project folder:

```sh
./install.sh
./diskos-installer doctor
```

For host-specific details, required tools, the firmware version check, and the graphical installer, follow [Installation](docs/INSTALL.md). Read the version currently on the Disc before choosing a firmware ZIP. In ReRound, check **Settings → Device → Device Info → Firmware**. In the stock interface, check **Settings → System Settings → About device**.

## 5. Install only after the release checks pass

The full flash step rewrites the Disc’s main system partition. The current ReRound branch has **not** passed the build and device checks needed for you to flash it. When a verified build is available, the installer guide explains how to provide it as a custom UI, verify the matching firmware, enter mask-ROM mode, confirm the flash, and restore stock.

The safe restore choices are below. Keep the installer’s state folder and saved stock image; do not use **Remove installer data** before restoring.

## Return to the original software

There are two different ways to go back. Switching the interface on the Disc is quick, but leaves diskOS installed. Restoring with a computer puts the stock FiiO system back.

### Option A: switch to the stock interface on the Disc

If the Disc still boots:

1. Open **Settings → Device → Default UI**.
2. Choose **Stock**.
3. Restart the Disc.

For a one-time stock boot, power the Disc off and hold **Volume Up** while turning it on; keep holding until the stock interface appears.

These choices select the stock interface but **do not remove diskOS**. Use the computer restore below to replace the installed system. If the Disc cannot boot to Settings, use the computer restore.

### Option B: restore stock with a computer

This is the full software restore. It requires the desktop installer and a USB data cable.

1. **Keep the recovery files.** Locate the installer’s state folder and copy its saved stock image to another safe place. Do not run cleanup or delete the installer data.
2. **Identify the Disc’s existing firmware version.** Use the version shown by the stock interface or ReRound. If you cannot tell which version is installed, stop and get help; guessing may make the installer refuse or put the wrong system on the Disc.
3. **Get the matching restore source.** Prefer **Restore stock** using the checksum-verified backup made by the installer. If there is no usable backup, provide the official FiiO ZIP for the *same firmware version already on the Disc*. Do not choose a newer version as an upgrade.
4. **Enter mask-ROM mode.** Power the Disc fully off. Hold **Volume Down** while connecting it directly to the computer with a USB data cable. The screen should remain black; that is expected.
5. **Open the installer and choose Restore stock.** On Windows, extract the complete installer package and choose **Restore stock firmware...**. On macOS, open the installer app and choose **Restore stock**. On Linux, run `./diskos-installer gui` from the installer folder.
6. **Check the restore source.** Use the saved stock image only if the installer validates it. If it is missing or invalid, choose the Disc's current firmware version and use **Get firmware** or **Browse...** for the matching official FiiO ZIP. The supported versions are listed in [Installation](docs/INSTALL.md#requirements). If you cannot identify the version or the installer refuses, stop; do not force the write.
7. **Read the Ready checklist and confirmation.** Confirm it says **Restore stock firmware...**, acknowledges the correct stock image, and begins the restore. Keep the cable connected, Disc powered, and computer awake until successful verification. Do not start another restore while one is running.
8. **Restart only after success.** Power-cycle the Disc and confirm that the stock FiiO interface starts.

On Linux or a source checkout, the saved-backup command is:

```sh
./diskos-installer restore-stock
```

If the backup is missing or damaged, supply the matching official firmware ZIP:

```sh
./diskos-installer restore-stock --firmware /path/to/matching-firmware.zip
```

The installer prompts for confirmation. Leave that confirmation enabled. On Windows, the equivalent commands are `diskos-installer-cli.exe restore-stock` or `diskos-installer-cli.exe restore-stock --firmware "C:\path\to\matching-firmware.zip"`. macOS users can restore from the graphical app; the installed app also includes a command-line executable, documented in [macOS setup](docs/INSTALL.md#macos).

Stock restore is **not a factory reset**. It replaces the system software and deactivates diskOS, but keeps the writable data area and SD card; inactive diskOS files may remain in the data area.

### If a flash or restore result is uncertain

If the installer reports a timeout, unknown result, or loses USB after writing may have started, leave the Disc powered and connected to the awake computer for **at least 25 minutes after the error**. Do not unplug, retry, or power-cycle during that wait. Then follow the recovery steps in [`RECOVERY.txt`](RECOVERY.txt) and [`docs/INSTALL.md`](docs/INSTALL.md#restore-stock-and-recover). Keep the full installer logs and state folder. Recovery is not guaranteed for every failure.

## More help

- [Full installation, firmware matching, and recovery guide](docs/INSTALL.md)
- [Hardware facts and compatibility limits](docs/HARDWARE.md)
- [ReRound build status](docs/REROUND.md)
- [Clone-local configuration example](config/device.example.json)
