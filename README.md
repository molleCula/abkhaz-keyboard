# Apswa: абхазская раскладка для Windows и Linux

Расположение букв взято из «Apswa 02» (2010). Что изменено:

- буквы ҭ ҷ ԥ ҵ қ ҳ ӡ ӷ набираются и в одно нажатие, через правый Alt; старый способ остался;
- через правый Alt набираются й щ ъ э я ю ё, `\` и `|`;
- раскладка называется Apswa и ставится под отдельным абхазским языком (`ab`), а не под русским.

## Установка

- Windows 10 и 11: `apswa-setup.exe`.
- Linux: пакет `.deb`, `.rpm` или `.tar.gz`, см. [инструкцию](linux/README.txt).

Готовые файлы собирает GitHub (вкладка Actions), а для тегов `v*` выкладывает в Releases.

## Сборка

Нужны mingw-w64 (`gcc-mingw-w64`), NSIS, `rpm`, `python3-pefile` и `dpkg-deb`:

    ./build.sh
    python3 tests/check.py   # Linux печатает то же, что Windows

Всё складывается в `dist/`.

Одно отличие Linux: Caps Lock не делает заглавной ё, набранную через правый Alt.

## Где что

- `src/kbdapswa.c`: сама раскладка, единственный источник для обеих систем;
- `linux/generate.py`: делает из неё файлы XKB и Compose;
- `installer/`: установщик Windows; `linux/`: пакеты Linux;
- `assets/`: иконка.
