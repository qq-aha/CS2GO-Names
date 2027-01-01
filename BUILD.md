# Сборка x86-64

В родительской папке разместите этот проект в каталоге Names, рядом с ним — зависимости. Используйте Git, Python 3 и AMBuild. Для Windows нужен x64 Native Tools Command Prompt, для Linux — окружение сборки SteamRT3 или SteamRT4 с AMBuild. Из родительской папки выполните

```sh
git clone --recursive https://github.com/alliedmodders/metamod-source.git mmsource-2.0
git clone -b cs2 https://github.com/alliedmodders/s2sdk.git hl2sdk-cs2
git clone https://github.com/alliedmodders/hl2sdk-manifests.git hl2sdk-manifests
python -m pip install setuptools git+https://github.com/alliedmodders/ambuild.git
cd Names
mkdir build
cd build
python ../configure.py --enable-optimize --sdks cs2
ambuild
```

Используйте python3 на Linux. Результат в package/cs2/addons. Упакуйте содержимое addons без внешней папки. При распространении предоставляйте LICENSE и соответствующие исходники рядом со сборкой.

Тест кодировщика из корня проекта в Linux

```sh
g++ -std=c++17 test.cpp -o /tmp/names-test && /tmp/names-test
```

До выпуска проверьте meta list, запрос A2S_PLAYER с ботами и без них, подключение человека, смену карты и отключение последнего игрока. Сверяйте с status. Автоматический тест не запускает игровой сервер.

Первоначальная DLL показывает v2.2-0-70fb33c из метаданных исходного проекта. Для повторения прежней маркировки используйте исходный тег v2.2 и поля version и url из его plugin-metadata.json. Пакеты SDK меняются, побайтовое совпадение не гарантируется.
