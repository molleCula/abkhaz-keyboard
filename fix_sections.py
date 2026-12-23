"""Make .data read+execute, as in layouts built by Microsoft's tools, and redo the PE checksum."""
import struct, sys

def checksum(b, at):
    total = 0
    padded = bytes(b[:at]) + bytes(4) + bytes(b[at + 4:]) + bytes(len(b) % 2)
    for (word,) in struct.iter_unpack('<H', padded):
        total += word
        total = (total & 0xFFFF) + (total >> 16)
    return total + len(b)

for path in sys.argv[1:]:
    b = bytearray(open(path, 'rb').read())
    pe = struct.unpack_from('<I', b, 0x3C)[0]
    count, opt_size = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
    for i in range(count):
        sec = pe + 24 + opt_size + 40 * i
        if b[sec:sec + 8].rstrip(b'\0') == b'.data':
            struct.pack_into('<I', b, sec + 36, 0x60000040)
    at = pe + 24 + 64
    struct.pack_into('<I', b, at, checksum(b, at))
    open(path, 'wb').write(b)
