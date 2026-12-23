#!/bin/sh
# Packs the Linux layout as .deb, .rpm and .tar.gz into dist/. Run through build.sh,
# which builds the amd64 DLL first.
set -eu
cd "$(dirname "$0")/.."
version=$(cat VERSION)
root=$PWD/build/root
rm -rf "$root" build/deb build/rpm build/tar

# The files, laid out as on the installed system. All packages share them.
install -d "$root/usr/share/X11/xkb/symbols" "$root/usr/share/apswa-keyboard" \
    "$root/usr/lib/apswa-keyboard" "$root/usr/bin"
python3 linux/generate.py dist/amd64/kbdapswa.dll \
    "$root/usr/share/X11/xkb/symbols/apswa" "$root/usr/share/apswa-keyboard/apswa.compose"
install -m 755 linux/package/register linux/package/maintscript "$root/usr/lib/apswa-keyboard/"
install -m 755 linux/package/apswa-compose "$root/usr/bin/"

# Debian, Ubuntu, Mint, Astra Linux
cp -a "$root" build/deb
install -d build/deb/DEBIAN
sed "s/VERSION/$version/" linux/deb/control > build/deb/DEBIAN/control
install -m 644 linux/deb/triggers build/deb/DEBIAN/triggers
printf '#!/bin/sh\nexec /usr/lib/apswa-keyboard/maintscript "$@"\n' > build/deb/DEBIAN/postinst
printf '#!/bin/sh\n[ "$1" = remove ] && /usr/lib/apswa-keyboard/maintscript remove\nexit 0\n' > build/deb/DEBIAN/prerm
chmod 755 build/deb/DEBIAN/postinst build/deb/DEBIAN/prerm
dpkg-deb --root-owner-group --build build/deb dist/apswa-keyboard.deb

# Fedora, RED OS, ALT, openSUSE
rpmbuild -bb --define "_topdir $PWD/build/rpm" --define "apswa_root $root" \
    --define "apswa_version $version" linux/apswa.spec > /dev/null
cp build/rpm/RPMS/noarch/*.rpm dist/apswa-keyboard.rpm

# Everything else, Arch and Manjaro included
install -d build/tar/apswa-keyboard
cp -a "$root/usr" linux/install.sh linux/uninstall.sh build/tar/apswa-keyboard/
tar -C build/tar --owner=0 --group=0 -czf dist/apswa-keyboard.tar.gz apswa-keyboard
cp linux/README.txt dist/README-linux.txt
