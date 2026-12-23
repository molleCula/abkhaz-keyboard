#!/bin/sh
set -eu
[ "$(id -u)" = 0 ] || exec sudo sh "$0" "$@"
[ -x /usr/lib/apswa-keyboard/maintscript ] && /usr/lib/apswa-keyboard/maintscript remove
rm -rf /usr/share/apswa-keyboard /usr/lib/apswa-keyboard
rm -f /usr/share/X11/xkb/symbols/apswa /usr/bin/apswa-compose
echo "Раскладка удалена."
