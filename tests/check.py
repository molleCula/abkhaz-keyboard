"""Types every key of the Linux layout with libxkbcommon and compares with the Windows tables.

Run after build.sh. Needs pefile, libxkbcommon and xkb-data.
"""
import ctypes as c
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from windows_tables import DEAD, NONE, XKB_KEYS, load

PACKAGE = ROOT / 'build/root/usr/share'
os.environ['XKB_CONFIG_EXTRA_PATH'] = str(PACKAGE / 'X11/xkb')
xkb = c.CDLL('libxkbcommon.so.0')


def function(name, result, *arguments):
    f = getattr(xkb, name)
    f.restype, f.argtypes = result, arguments
    return f


class Names(c.Structure):
    _fields_ = [(n, c.c_char_p) for n in ('rules', 'model', 'layout', 'variant', 'options')]


P, U, S = c.c_void_p, c.c_uint32, c.c_char_p
context = function('xkb_context_new', P, c.c_int)(0)
keymap = function('xkb_keymap_new_from_names', P, P, c.POINTER(Names), c.c_int)(
    context, Names(b'evdev', b'pc105', b'apswa', b'', b''), 0)
assert keymap, 'the keymap does not compile'
state = function('xkb_state_new', P, P)(keymap)
key_by_name = function('xkb_keymap_key_by_name', U, P, S)
mod_index = function('xkb_keymap_mod_get_index', U, P, S)
set_mods = function('xkb_state_update_mask', c.c_int, P, U, U, U, U, U, U)
get_sym = function('xkb_state_key_get_one_sym', U, P, U)
get_text = function('xkb_state_key_get_utf8', c.c_int, P, U, S, c.c_size_t)
sym_name = function('xkb_keysym_get_name', c.c_int, U, S, c.c_size_t)

SHIFT = 1 << mod_index(keymap, b'Shift')
CAPS = 1 << mod_index(keymap, b'Lock')
ALTGR = 1 << mod_index(keymap, b'Mod5')


def press(name, mods, locked=0):
    set_mods(state, mods, 0, locked, 0, 0, 0)
    code = key_by_name(keymap, name.encode())
    buffer = c.create_string_buffer(64)
    sym = get_sym(state, code)
    get_text(state, code, buffer, 64)
    text = buffer.value.decode()
    sym_name(sym, buffer, 64)
    return sym, buffer.value.decode(), text


keys, dead = load(ROOT / 'dist/amd64/kbdapswa.dll')
failures, checked = [], 0
for vk, name in XKB_KEYS.items():
    attributes, chars = keys[vk]
    for column, mods in ((0, 0), (1, SHIFT), (3, ALTGR), (4, SHIFT | ALTGR)):
        want = chars[column]
        if want == NONE:
            continue
        for locked in (0, CAPS):
            # XKB has no key type for "Caps Lock only with AltGr", so ё ignores it on Linux.
            if locked and column >= 3 and not attributes & 1:
                continue
            # Caps Lock swaps the Shift columns of the keys marked for it.
            if locked and attributes & (4 if column >= 3 else 1):
                want = chars[column ^ 1 if column < 2 else 7 - column]
            else:
                want = chars[column]
            _, symbol, text = press(name, mods, locked)
            checked += 1
            ok = symbol.startswith('dead_') if want == DEAD else text == chr(want)
            if not ok:
                failures.append(f'{name} mods={mods} caps={bool(locked)}: {symbol} {text!r}')

# Dead keys: feed real key presses into a Compose table made of our file alone.
table = function('xkb_compose_table_new_from_buffer', P, P, S, c.c_size_t, S, c.c_int, c.c_int)
source = (PACKAGE / 'apswa-keyboard/apswa.compose').read_bytes()
compose = table(context, source, len(source), b'C.UTF-8', 1, 0)
assert compose, 'the Compose file does not parse'
cstate = function('xkb_compose_state_new', P, P, c.c_int)(compose, 0)
feed = function('xkb_compose_state_feed', c.c_int, P, U)
result = function('xkb_compose_state_get_utf8', c.c_int, P, S, c.c_size_t)

typed = {}  # character -> the keysym that types it
for vk, name in XKB_KEYS.items():
    for column, mods in ((4, SHIFT | ALTGR), (3, ALTGR), (1, SHIFT), (0, 0)):
        if keys[vk][1][column] not in (NONE, DEAD):
            typed[keys[vk][1][column]] = press(name, mods)[0]
typed[0x20] = 0x20
typed[0x00A0] = press('TLDE', 0)[0]
typed[0x0301] = press('BKSL', 0)[0]

for (first, second), want in dead.items():
    if second not in typed:
        continue
    feed(cstate, typed[first])
    feed(cstate, typed[second])
    buffer = c.create_string_buffer(64)
    result(cstate, buffer, 64)
    checked += 1
    if buffer.value.decode() != chr(want):
        failures.append(f'dead {first:04X} + {chr(second)!r}: {buffer.value.decode()!r}')

print(f'{checked} key presses checked, {len(failures)} failed')
print('\n'.join(failures[:40]))
sys.exit(1 if failures else 0)
