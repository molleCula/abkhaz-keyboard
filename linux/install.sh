#!/bin/sh
# Installs Apswa on a distribution that uses neither .deb nor .rpm.
set -eu
[ "$(id -u)" = 0 ] || exec sudo sh "$0" "$@"
cd "$(dirname "$0")"
[ -d /usr/share/X11/xkb/symbols ] || { echo "Не найдены файлы XKB в /usr/share/X11/xkb." >&2; exit 1; }
cp -R usr/. /usr/
/usr/lib/apswa-keyboard/maintscript configure
echo "Готово. Выйдите из системы, войдите снова и добавьте раскладку «Аԥсуа» в настройках клавиатуры."
echo "После обновления системы раскладка может пропасть из списка: тогда запустите install.sh ещё раз."
