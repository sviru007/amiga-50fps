#!/bin/sh
# Usage: ./build.sh /path/to/zig      (made with Zig 0.17.1, also on PyPI as "ziglang")
# Builds gods_music.wasm, the synth engine inside gods.html (there it is stored gzipped, as MUSIC_WASM).
S=mt32emu/src
SRC=$(ls $S/*.cpp $S/sha1/*.cpp | grep -v "FileStream\|SampleRateConverter\|VersionTagging")
"$1" c++ -target wasm32-wasi -mexec-model=reactor -O3 -s -w -fno-exceptions -fno-rtti -DBIBL -DMT32EMU_STATIC \
  -I include -I include/mt32emu -I $S gods_music.cpp $SRC \
  -Wl,--export=graj -Wl,--export=kod -Wl,--export=bufor -Wl,--export=zwolnij -o gods_music.wasm
