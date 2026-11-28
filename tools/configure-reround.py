#!/usr/bin/env python3
"""Generate a private ReRound UI config header from config/device.local.json."""
import argparse
import hashlib
import json
import os
import secrets
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCAL = ROOT / "config" / "device.local.json"
EXAMPLE = ROOT / "config" / "device.example.json"
OUTPUT = ROOT / "ui" / "reround_config.local.h"
ITERATIONS = 120_000

def c_string(value):
    if any(ord(ch) < 32 and ch not in "\n\t" for ch in value):
        raise ValueError("owner information cannot contain control characters")
    escaped = value.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t")
    return '"' + escaped + '"'

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--init", action="store_true", help="copy the safe example to config/device.local.json")
    args = parser.parse_args()
    if args.init and not LOCAL.exists():
        LOCAL.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(EXAMPLE, LOCAL)
        os.chmod(LOCAL, 0o600)
        print("Created config/device.local.json. Add your PIN and owner details there, then run this tool again.")
        return 0
    if not LOCAL.exists():
        print("Missing config/device.local.json. Run: python3 tools/configure-reround.py --init", file=sys.stderr)
        return 2
    try:
        cfg = json.loads(LOCAL.read_text(encoding="utf-8"))
        pin = cfg.get("pin", "")
        if not isinstance(pin, str) or (pin and (not pin.isascii() or not pin.isdigit() or len(pin) > 6)):
            raise ValueError("PIN must be blank or 1 to 6 ASCII digits.")
        timeout = cfg.get("lockTimeoutIndex", 5)
        if not isinstance(timeout, int) or not 0 <= timeout <= 8:
            raise ValueError("lockTimeoutIndex must be an integer from 0 to 8.")
        owner = cfg.get("ownerInfo", {})
        if not isinstance(owner, dict):
            raise ValueError("ownerInfo must be an object.")
        for key in ("name", "phone", "email", "extraLabel", "extraValue", "message"):
            value = owner.get(key, "")
            if not isinstance(value, str) or len(value.encode("utf-8")) > 320:
                raise ValueError("ownerInfo fields must be strings up to 320 UTF-8 bytes.")
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        print(str(exc), file=sys.stderr)
        return 2
    salt = secrets.token_bytes(16) if pin else bytes(16)
    digest = hashlib.pbkdf2_hmac("sha256", pin.encode("ascii"), salt, ITERATIONS) if pin else bytes(32)
    entries = {
        "REROUND_LOCK_ENABLED": "1" if pin else "0",
        "REROUND_PIN_LENGTH": str(len(pin)),
        "REROUND_PIN_SALT_HEX": c_string(salt.hex()),
        "REROUND_PIN_HASH_HEX": c_string(digest.hex()),
        "REROUND_PIN_ITERATIONS": str(ITERATIONS),
        "REROUND_LOCK_TIMEOUT_DEFAULT": str(timeout),
        "REROUND_OWNER_NAME": c_string(owner.get("name", "")),
        "REROUND_OWNER_PHONE": c_string(owner.get("phone", "")),
        "REROUND_OWNER_EMAIL": c_string(owner.get("email", "")),
        "REROUND_OWNER_EXTRA_LABEL": c_string(owner.get("extraLabel", "")),
        "REROUND_OWNER_EXTRA_VALUE": c_string(owner.get("extraValue", "")),
        "REROUND_OWNER_MESSAGE": c_string(owner.get("message", "")),
    }
    body = "/* Generated locally; do not commit. */\n#ifndef REROUND_CONFIG_LOCAL_H\n#define REROUND_CONFIG_LOCAL_H\n"
    body += "".join(f"#define {key} {value}\n" for key, value in entries.items())
    body += "#endif\n"
    OUTPUT.write_text(body, encoding="utf-8")
    os.chmod(OUTPUT, 0o600)
    print(f"Wrote {OUTPUT.relative_to(ROOT)}. Only a salted derived PIN hash is written to the build input.")
    print("Owner details become visible on the Disc's lock screen. Keep the local config and built binary private.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
