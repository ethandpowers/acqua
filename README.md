# Acqua

## Building

### Requirements

- A C++20 compiler with `std::format` support (GCC 13+ or Clang 17+)
- CMake 3.15+
- git
- pkg-config
- libmodbus
- OpenSSL (required by the MariaDB connector)

### Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

The binary is written to `build/acqua`.

## Running

acqua reads its configuration from `~/.config/acqua/acqua.yaml`. An example
is in [`example/config/acqua.yaml`](example/config/acqua.yaml):
