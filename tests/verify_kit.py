"""Offline checks for the exact release files. No device is written."""
import hashlib
from pathlib import Path
import struct
import subprocess
import sys
import runpy
from unittest.mock import patch

root = Path(__file__).resolve().parents[1]
kit = root / 'firmware/1.1.1'
installer = runpy.run_path(str(kit/'install.py'))
installer['check']()
with patch('subprocess.check_output',return_value='Detected flash size: 4MB'), patch('subprocess.run') as flash:
    try:
        installer['install']('mock')
    except SystemExit:
        pass
    else:
        raise AssertionError('4MB should be rejected')
    flash.assert_not_called()
table=(kit/'partitions.bin').read_bytes()
for i,expected in enumerate([(1,2,0x9000,0x5000),(1,0,0xe000,8192),(0,16,65536,0x330000),(0,17,0x340000,0x330000)]):
    assert struct.unpack_from('<HBBII',table,i*32)==(0x50aa,*expected)
ota=(root/'include/ota_runtime.h').read_text()
loader=(kit/'bootloader.bin').read_bytes()
assert str(len(loader)) in ota and hashlib.sha256(loader).hexdigest() in ota
app=(kit/'firmware.bin').read_bytes()
assert len(app)<=0x330000 and b'ThermoLogger-S3/rollback-v1/8MB' in app
assert b'Firmware 1.1.1' in app
for name in ['firmware.bin','bootloader.bin']:
    info=subprocess.check_output([sys.executable,'-m','esptool','--chip','esp32s3','image_info',str(kit/name)],text=True)
    assert info.count('(valid)')==2,info
print('Image checksums, target, loader, slots and 4MB refusal OK')
