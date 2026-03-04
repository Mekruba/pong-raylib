# pong-raylib

A simple Pong clone written in C using [raylib](https://www.raylib.com/).

## Features

- Title screen and game state management
- Two-player local controls (keyboard)
- CPU-controlled opponent on the right paddle
- Score tracking

## Controls

| Action | Player 1 | Player 2 |
|--------|----------|----------|
| Move up | W | Up arrow |
| Move down | S | Down arrow |
| Serve | Space | Space |

## Requirements

- CMake 3.15 or higher
- A C11-compatible compiler (GCC, Clang, MSVC)
- Git (to clone with submodules)

raylib is included as a subdirectory under `external/raylib`. No separate installation is needed.

## Building

Clone the repository with submodules:

```bash
git clone --recurse-submodules https://github.com/Mekruba/pong-raylib.git
cd pong-raylib
```

If you already cloned without submodules:

```bash
git submodule update --init --recursive
```

Configure and build:

```bash
cmake -B build
cmake --build build
```

The compiled binary will be at `build/pong-raylib` (or `build/pong-raylib.exe` on Windows).

## Running

```bash
./build/pong-raylib
```

## Project Structure

```
pong-raylib/
  src/
    main.c          # All game logic and rendering
  external/
    raylib/         # raylib source (git submodule)
  CMakeLists.txt
```

## License

This project is licensed under the Apache License 2.0. See [LICENSE](LICENSE) for details.

### Third-party licenses

- **raylib** - zlib license. See `external/raylib/LICENSE`.
