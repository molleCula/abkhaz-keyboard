<p align="center"><img src="docs/icon.png" width="96" alt=""></p>

<h1 align="center">Apswa: Abhazca klavye</h1>

<p align="center"><a href="README.md">Русский</a> · <a href="README.en.md">English</a> · <b>Türkçe</b></p>

Windows ve Linux için Abhazca klavye düzeni. Harflerin yerleri alışılmış “Apswa 02” (2010) ile aynı, yazmak ise artık daha kolay.

![Apswa klavye düzeni](docs/keyboard.png)

Yeşil: kendi tuşunda duran Abhaz harfleri. Kırmızı: sağ Alt (AltGr) ile yazılanlar. Turuncu: iki basışlı giriş tuşları. Gri Latin harfleri, tuşun ABD (QWERTY) klavyesindeki yerini gösterir.

## Özellikler

- Abhaz alfabesinin bütün harfleri Unicode ile (eski ҕ ve ҧ değil, ӷ ve ԥ);
- ҭ ҷ ԥ ҵ қ ҳ ӡ ӷ sağ Alt ile tek basışta; eski iki basışlı yöntem de çalışır;
- Rusça й щ ъ э я ю ё ile `\` ve `|` sağ Alt üzerinde;
- Windows’ta Rusçanın içindeki bir düzen değil, ayrı bir dil;
- Windows için tek dosyalık kurulum programı, Linux için paketler.

## Yazım

**Tek basış:** sağ Alt tuşunu basılı tutup tuşa basın. Büyük harf için Shift ekleyin.

| AltGr + | Q | W | R | U | O | P | [ | ] | G | ' | Z | X | N | . |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | й | ҵ | қ | ӷ | щ | ӡ | ҳ | ъ | ԥ | э | я | ҷ | ҭ | ю |

**İki basış:** önce `` ` `` veya `\`, sonra harf.

| `` ` `` / `\` + | т | ч | п | ц | к | х | з | г |
|---|---|---|---|---|---|---|---|---|
| = | ҭ | ҷ | ԥ | ҵ | қ | ҳ | ӡ | ӷ |

İki kez `` ` `` **ё**, iki kez `\` **\\** yazar. Eşi olmayan bir harften önce fazladan bir şey yazılmaz.

## Kurulum

Hazır dosyalar [Releases](../../releases) bölümündedir. Orası henüz boşsa, [Actions](../../actions) sekmesindeki son derlemeden indirin.

### Windows 10 / 11

1. `apswa-setup.exe` dosyasını çalıştırın. Dosyanın dijital imzası yoktur: Windows uyarırsa “Ek bilgi” → “Yine de çalıştır” seçeneğini kullanın.
2. Bilgisayarı yeniden başlatın.
3. Dili her zamanki gibi değiştirin (Win + Boşluk). Görev çubuğunda “АБК” yazar.

Kaldırmak için: Ayarlar → Uygulamalar → “Аԥсуа (Apswa)”. 32 ve 64 bit Windows desteklenir, ARM henüz desteklenmiyor. Kurulum programının iletileri Rusçadır.

### Linux

| Sistem | Komut |
|---|---|
| Ubuntu, Debian, Mint, Astra | `sudo apt install ./apswa-keyboard.deb` |
| Fedora, RED OS | `sudo dnf install ./apswa-keyboard.rpm` |
| openSUSE | `sudo zypper install ./apswa-keyboard.rpm` |
| ALT | `sudo apt-get install ./apswa-keyboard.rpm` |
| Arch, Manjaro, … | `tar -xzf apswa-keyboard.tar.gz && ./apswa-keyboard/install.sh` |

Sonra oturumu kapatıp yeniden açın ve klavye ayarlarından “Аԥсуа” düzenini ekleyin. `` ` `` ve `\` ile iki basışlı yazım için kendi kullanıcınızla bir kez `apswa-compose` komutunu çalıştırın. Linux’ta Caps Lock, sağ Alt ile yazılan ё harfini büyütmez.

## Neler denendi

Windows sürümü gerçek bir bilgisayarda denendi. Linux sürümü otomatik olarak sınanır (her tuş Windows’takiyle aynı karakteri yazar) ve Ubuntu, Fedora, openSUSE ile Debian kapsayıcılarına kurulmuştur. Gerçek bir Linux masaüstünde henüz denenmedi: sorun görürseniz [Issues](../../issues) bölümüne yazın.

## Kaynaktan derleme

mingw-w64, NSIS, `rpm`, `dpkg-deb`, `python3-pefile`, resim için de Pillow ve DejaVu yazı tipleri gerekir.

    ./build.sh
    python3 tests/check.py
    python3 docs/make_picture.py

Düzen tek bir dosyada tanımlanır, `src/kbdapswa.c`: Windows ve Linux sürümleri ile yukarıdaki resim ondan üretilir.

## Lisans

[MIT](LICENSE)
