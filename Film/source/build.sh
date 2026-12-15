#!/bin/zsh
set -eu
cd "$(dirname "$0")"/../..
mkdir -p Film/{build,review,score} Deliver
clang++ -std=c++20 -fobjc-arc -fno-math-errno -O3 -DNDEBUG -Wall -Wno-unused-function -Wno-missing-braces -Wno-unused-variable -Wno-deprecated-declarations -I/opt/homebrew/opt/ffmpeg/include -L/opt/homebrew/opt/ffmpeg/lib -lavcodec -lavformat -lavutil -lswscale -framework Foundation -framework Metal -framework CoreGraphics -framework ImageIO -framework UniformTypeIdentifiers Film/source/main.mm -o Film/build/evolution.next
mv -f Film/build/evolution.next Film/build/evolution
