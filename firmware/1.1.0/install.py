"""Install ThermoLogger S3 over USB without erasing the NVS partition."""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
IMAGES = {"bootloader.bin": 0, "partitions.bin": 0x8000,
          "boot_app0.bin": 0xe000, "firmware.bin": 0x10000}


def check():
    hashes = {}
    for line in (ROOT / "SHA256SUMS.txt").read_text().splitlines():
        digest, name = line.split()
        hashes[name] = digest
    for name in IMAGES:
        data = (ROOT / name).read_bytes()
        if hashlib.sha256(data).hexdigest() != hashes.get(name):
            raise SystemExit("Fehlerhafte Datei: " + name)
    print("Alle vier Dateien geprüft.", flush=True)


def install(port):
    command = [sys.executable, "-m", "esptool", "--chip", "esp32s3",
               "--port", port, "--baud", "460800", "--after", "no_reset"]
    probe = subprocess.check_output(command + ["flash_id"], text=True)
    print(probe)
    size = re.search(r"Detected flash size:\s*(\d+)MB", probe)
    if not size or int(size.group(1)) < 8:
        raise SystemExit("Mindestens 8 MB Flash erforderlich. Abbruch.")
    args = ["write_flash", "--flash_mode", "keep", "--flash_size", "keep",
            "--flash_freq", "keep"]
    for name, address in IMAGES.items():
        args.extend([hex(address), str(ROOT / name)])
    subprocess.run(command + args, check=True)
    print("Jetzt BOOT loslassen und RESET drücken. Zugangsdaten sichern. Strg+C beendet die Anzeige.", flush=True)
    import serial
    with serial.Serial(port, 115200, timeout=1) as monitor:
        monitor.dtr = monitor.rts = False
        try:
            while True:
                print(monitor.readline().decode(errors="replace"), end="", flush=True)
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", help="USB-Port, z. B. COM5 oder /dev/ttyUSB0")
    args = parser.parse_args()
    check()
    if args.port:
        install(args.port)
