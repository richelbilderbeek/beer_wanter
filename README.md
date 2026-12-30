# Beer Wanter

<!-- markdownlint-disable MD013 --><!-- Badges cannot be split up over lines, hence will break 80 characters per line -->

[![Check build](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_build.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_build.yaml)
[![check_links](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_links.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_links.yaml)
[![Check markdown](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_markdown.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_markdown.yaml)
[![Check spelling](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_spelling.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/check_spelling.yaml)
[![codecov](https://codecov.io/gh/richelbilderbeek/beer_wanter/branch/main/graph/badge.svg)](https://app.codecov.io/gh/richelbilderbeek/beer_wanter/tree/main)
[![Create Zensical website](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/create_zensical_website.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/beer_wanter/actions/workflows/create_zensical_website.yaml)

<!-- markdownlint-enable MD013 -->

[Game](https://github.com/richelbilderbeek/Games) in which you have to click on the beer, written in C++ using Qt6.

[Play it in your browser](https://richelbilderbeek.github.io/beer_wanter/play/).

![The menu of Beer Wanter](docs/screenshots/menu.png)

![Beer Wanter](docs/screenshots/game.png)

## Building

The [build workflow](.github/workflows/build.yml) produces a Linux version
(artifact `BeerWanter-linux-x86_64`), a Debian package
(artifact `beer_wanter_debian`), a Windows version
(artifact `beer_wanter_windows`) and a WebAssembly version
(artifact `BeerWanter-wasm`). The last three are put on the website.

Desktop, which needs Qt6 and Boost.Test:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
build/BeerWanterDesktop
```

To build the Debian package, on Debian or Ubuntu:

```bash
sudo apt install build-essential cmake debhelper libgl-dev qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

WebAssembly, which needs Qt6 for WebAssembly, the desktop Qt6 of the same
version and the matching [Emscripten](https://doc.qt.io/qt-6/wasm.html):

```bash
/path/to/Qt/6.8.3/wasm_singlethread/bin/qt-cmake -S . -B build-wasm \
  -DCMAKE_BUILD_TYPE=Release -DQT_HOST_PATH=/path/to/Qt/6.8.3/gcc_64
cmake --build build-wasm
```

## External links

* [Richel Bilderbeek's games](https://github.com/richelbilderbeek/Games)
