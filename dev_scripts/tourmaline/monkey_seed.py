"""Tourmaline: copies of the autopilot ROM with different seeds (used by monkey.sh)."""
import struct
import sys

rom, runs, first, out = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
data = bytearray(open(rom, 'rb').read())
i = data.index(struct.pack('<II', 0x5EED1234, 1))
for k in range(first, first + runs):
    data[i + 4:i + 8] = struct.pack('<I', k)
    open('%s/%d.gba' % (out, k), 'wb').write(data)
