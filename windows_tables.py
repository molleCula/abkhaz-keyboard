"""Reads the key tables back out of a built layout DLL (needs pefile)."""
import struct

import pefile

NONE, DEAD = 0xF000, 0xF001


def load(path):
    """Returns ({virtual key: (attributes, characters)}, {(dead, char): result}) of the amd64 DLL."""
    pe = pefile.PE(str(path))
    data, base = pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
    word = lambda a: struct.unpack_from('<H', data, a)[0]

    def pointer(a):
        value = struct.unpack_from('<Q', data, a)[0]
        return value - base if value else 0

    # KbdLayerDescriptor starts with "lea rax, [rip + offset of the tables]".
    entry = pe.DIRECTORY_ENTRY_EXPORT.symbols[0].address
    assert data[entry:entry + 3] == b'\x48\x8d\x05', 'expected the amd64 DLL'
    tables = entry + 7 + struct.unpack_from('<i', data, entry + 3)[0]

    keys, group = {}, pointer(tables + 8)
    while pointer(group):
        row, columns, size = pointer(group), data[group + 8], data[group + 9]
        while data[row]:
            if data[row] != 0xFF:  # rows that only name a dead character
                chars = [word(row + 2 + 2 * i) for i in range(columns)]
                keys[data[row]] = (data[row + 1], chars + [NONE] * (5 - columns))
            row += size
        group += 16

    dead, row = {}, pointer(tables + 16)
    while struct.unpack_from('<I', data, row)[0]:
        both, result, _ = struct.unpack_from('<IHH', data, row)
        dead[both >> 16, both & 0xFFFF] = result
        row += 8
    return keys, dead


# Virtual key -> XKB key name, for the main block of a PC keyboard.
XKB_KEYS = {0xC0: 'TLDE', 0xBD: 'AE11', 0xBB: 'AE12', 0xDB: 'AD11', 0xDD: 'AD12', 0xDC: 'BKSL',
            0xBA: 'AC10', 0xDE: 'AC11', 0xE2: 'LSGT', 0xBC: 'AB08', 0xBE: 'AB09', 0xBF: 'AB10'}
for row, letters in (('AE', '1234567890'), ('AD', 'QWERTYUIOP'), ('AC', 'ASDFGHJKL'), ('AB', 'ZXCVBNM')):
    XKB_KEYS.update({ord(c): f'{row}{i:02}' for i, c in enumerate(letters, 1)})
