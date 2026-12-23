Name:       apswa-keyboard
Version:    %{apswa_version}
Release:    1
Summary:    Apswa, an Abkhaz keyboard layout
License:    MIT
BuildArch:  noarch
# No automatic dependencies: one package serves several distributions.
AutoReqProv: no

%description
The same keys as the Apswa layout for Windows.

%install
cp -a %{apswa_root}/. %{buildroot}/

%files
/usr/share/X11/xkb/symbols/apswa
/usr/share/apswa-keyboard
/usr/lib/apswa-keyboard
/usr/bin/apswa-compose

%post
/usr/lib/apswa-keyboard/maintscript configure

# The layout list is replaced when the XKB data is updated.
%triggerin -- xkeyboard-config, xkeyboard-config-2
/usr/lib/apswa-keyboard/maintscript triggered

%preun
if [ "$1" = 0 ]; then /usr/lib/apswa-keyboard/maintscript remove; fi
