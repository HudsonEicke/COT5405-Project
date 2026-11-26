# COT5405-Project

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (e.g. g++ 9+ or clang 10+)

## Building

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

This produces an optimized (Release) executable at `build/main`.

For a debug build with symbols and no optimization:

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

After adding a new `.cpp` file, list it in `add_executable(...)` in `CMakeLists.txt`.

## Running

```bash
./build/main [seed]
```

`seed` is optional and seeds the random flow network generator, so the same seed always produces the same network. It must be a non-negative integer no larger than 4294967295. If omitted, the default seed `12345` is used.

```bash
./build/main        # uses seed 12345
./build/main 42     # uses seed 42
```
