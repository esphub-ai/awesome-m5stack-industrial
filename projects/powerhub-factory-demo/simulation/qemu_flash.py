"""Prepare an ESP32-S3 QEMU image from the repository's 16 MiB EspHub layout."""
from binascii import crc32
from pathlib import Path
from struct import pack
import sys

build, app, output = map(Path, sys.argv[1:])
flash = bytearray(b'\xff' * (16 * 1024 * 1024))

def put(offset, data):
    end = offset + len(data)
    if end > len(flash):
        raise ValueError('Data exceeds the 16 MiB flash image')
    flash[offset:end] = data

put(0x0000, (build / 'bootloader/bootloader.bin').read_bytes())
put(0x8000, (build / 'partition_table/partition-table.bin').read_bytes())
sequence = pack('<I', 3)
put(0xf000, sequence + b'\xff' * 24 + pack('<I', crc32(sequence, 0xffffffff)))
app_bytes = app.read_bytes()
if len(app_bytes) > 0x800000:
    raise ValueError('Application exceeds the 8 MiB app slot')
put(0x220000, app_bytes)
output.write_bytes(flash)
