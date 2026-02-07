## imgviewer

An image viewer written in C++ using SDL3.

Tested on Linux, may or may not work on other platforms.

Either specify the image's filepath (relative or absolute) as an argument when launching the program, or specify at runtime after executing.

Build using CMake. No special build flags are necessary. You can use the provided `conf.sh` script for configuration, but it is not necessary.
If you don't have SDL3 or SDL3_image downloaded locally, they will be downloaded by CMake at configure time.

- cmake -S . -B build -G "Ninja Multi-Config"
- cmake --build build --config Debug
- ./build/Debug/imgviewer
