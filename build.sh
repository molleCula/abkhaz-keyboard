#!/bin/sh
# Builds everything into dist/: apswa-setup.exe (also zipped) and apswa-keyboard.zip for Windows,
# apswa-keyboard .deb, .rpm and .tar.gz for Linux. Needs mingw-w64, nsis, python3-pefile and rpm.
set -eu
cd "$(dirname "$0")"
rm -rf build dist && mkdir -p build dist/amd64 dist/wow64 dist/i386

build() { # arch, tool prefix, extra compiler flags
    "$2-windres" src/kbdapswa.rc -O coff -o "build/$1.res.o"
    "$2-gcc" -shared -nostdlib -Os -s -Wall -Werror -fshort-wchar \
        -ffreestanding -fno-asynchronous-unwind-tables -fno-ident $3 \
        src/kbdapswa.c src/kbdapswa.def "build/$1.res.o" -o "dist/$1/kbdapswa.dll" \
        -Wl,-T,src/kbd.ld -Wl,-e,0 -Wl,--subsystem,native -Wl,--dynamicbase \
        -Wl,--exclude-all-symbols -Wl,--enable-stdcall-fixup
}
build amd64 x86_64-w64-mingw32 ""
build wow64 i686-w64-mingw32 "-DBUILD_WOW6432"
build i386  i686-w64-mingw32 ""

python3 fix_sections.py dist/*/kbdapswa.dll
cp installer/*.ps1 installer/*.cmd installer/*.txt dist/
(cd dist && python3 -m zipfile -c ../build/apswa-keyboard.zip .)
mv build/apswa-keyboard.zip dist/
cp installer/setup.nsi assets/apswa.ico dist/
(cd dist && makensis -V2 -INPUTCHARSET UTF8 setup.nsi && rm setup.nsi apswa.ico)
(cd dist && python3 -m zipfile -c apswa-setup.zip apswa-setup.exe)
linux/build.sh
