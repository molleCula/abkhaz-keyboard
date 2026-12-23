<p align="center"><img src="docs/icon.png" width="96" alt=""></p>

<h1 align="center">Apswa: Abkhaz keyboard</h1>

<p align="center"><a href="README.md">Русский</a> · <b>English</b> · <a href="README.tr.md">Türkçe</a></p>

An Abkhaz keyboard layout for Windows and Linux. The letters are where they were in the familiar “Apswa 02” (2010), and typing is now easier.

![Apswa layout](docs/keyboard.png)

Green: Abkhaz letters on their own keys. Red: typed with the right Alt (AltGr). Orange: keys for two-press input. The grey Latin letters show where each key is on a US keyboard.

## Features

- every letter of the Abkhaz alphabet in Unicode (ӷ and ԥ, not the old ҕ and ҧ);
- ҭ ҷ ԥ ҵ қ ҳ ӡ ӷ with one press through the right Alt; the old two-press way still works;
- Russian й щ ъ э я ю ё, plus `\` and `|`, on the right Alt;
- on Windows it is a language of its own, not a layout inside Russian;
- a single-file installer for Windows and packages for Linux.

## Typing

**One press:** hold the right Alt and press the key. Add Shift for a capital.

| AltGr + | Q | W | R | U | O | P | [ | ] | G | ' | Z | X | N | . |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | й | ҵ | қ | ӷ | щ | ӡ | ҳ | ъ | ԥ | э | я | ҷ | ҭ | ю |

**Two presses:** first `` ` `` or `\`, then the letter.

| `` ` `` / `\` + | т | ч | п | ц | к | х | з | г |
|---|---|---|---|---|---|---|---|---|
| = | ҭ | ҷ | ԥ | ҵ | қ | ҳ | ӡ | ӷ |

`` ` `` twice gives **ё**, `\` twice gives **\\**. Before a letter that has no pair, nothing extra is typed.

## Installation

Ready-made files are under [Releases](../../releases). If there are none yet, take them from the latest run on the [Actions](../../actions) tab.

### Windows 10 / 11

1. Run `apswa-setup.exe`. The file is not signed: if Windows warns you, choose “More info” → “Run anyway”.
2. Restart the computer.
3. Switch languages as usual (Win + Space). The taskbar shows “АБК”.

To remove it: Settings → Apps → “Аԥсуа (Apswa)”. 32-bit and 64-bit Windows are supported, ARM is not yet. The installer’s messages are in Russian.

### Linux

| System | Command |
|---|---|
| Ubuntu, Debian, Mint, Astra | `sudo apt install ./apswa-keyboard.deb` |
| Fedora, RED OS | `sudo dnf install ./apswa-keyboard.rpm` |
| openSUSE | `sudo zypper install ./apswa-keyboard.rpm` |
| ALT | `sudo apt-get install ./apswa-keyboard.rpm` |
| Arch, Manjaro, … | `tar -xzf apswa-keyboard.tar.gz && ./apswa-keyboard/install.sh` |

Then log out, log in again and add the “Аԥсуа” layout in the keyboard settings. For two-press input with `` ` `` and `\`, run `apswa-compose` once as your own user. On Linux, Caps Lock does not capitalise ё typed with the right Alt.

## What has been tested

The Windows layout has been tried on a real computer. The Linux version is checked automatically (every key types the same as on Windows) and was installed in Ubuntu, Fedora, openSUSE and Debian containers. It has not been tried on a real Linux desktop yet: please report problems in [Issues](../../issues).

## Building from source

You need mingw-w64, NSIS, `rpm`, `dpkg-deb`, `python3-pefile`, and for the picture Pillow and the DejaVu fonts.

    ./build.sh
    python3 tests/check.py
    python3 docs/make_picture.py

The layout is described in one file, `src/kbdapswa.c`: the Windows and Linux versions and the picture above all come from it.

## License

[MIT](LICENSE)
