# DINOCODE

## install in debian 

```bash

sudo apt update &&
sudo apt install -y git cmake build-essential libgl1-mesa-dev libx11-dev libxcursor-dev libxinerama-dev libxrandr-dev libxi-dev libasound2-dev libpulse-dev &&
sed -i 's|#include "/data/data/com.termux/files/home/raylib/src/raylib.h"|#include <raylib.h>|' main.cpp &&
git clone --depth 1 https://github.com/raysan5/raylib.git /tmp/raylib-src &&
cmake -S /tmp/raylib-src -B /tmp/raylib-build -DBUILD_EXAMPLES=OFF -DBUILD_SHARED_LIBS=ON &&
sudo cmake --build /tmp/raylib-build -j"$(nproc)" --target install &&
sudo ldconfig &&
g++ main.cpp -o dino -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 &&
./dino README.md
```
