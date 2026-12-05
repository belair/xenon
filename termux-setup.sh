#!/data/data/com.termux/files/usr/bin/bash
set -euo pipefail

pkg update -y
pkg install -y git cmake ninja clang make openssl zlib libsodium

workdir="$HOME/.cache/xenon-dpp"
if [ ! -f "$PREFIX/include/dpp/dpp.h" ] || [ ! -f "$PREFIX/lib/libdpp.so" ]; then
    rm -rf "$workdir"
    mkdir -p "$(dirname "$workdir")"
    git clone --depth 1 --branch v10.1.7 https://github.com/brainboxdotcc/DPP.git "$workdir"
    cmake -S "$workdir" -B "$workdir/build" -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX="$PREFIX" \
        -DBUILD_VOICE_SUPPORT=OFF \
        -DDPP_BUILD_TEST=OFF \
        -DDPP_NO_VCPKG=ON \
        -DDPP_NO_CONAN=ON
    cmake --build "$workdir/build" --parallel 2
    cmake --install "$workdir"
fi

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DXENON_WITH_DPP=ON
cmake --build build --parallel 2

echo
echo "Build complete."
echo "Set DISCORD_TOKEN=... in .env, then run ./build/xenon"
