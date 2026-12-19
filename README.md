# Physics

A C++17 physics and Raylib 3D visualization demo. It creates two physics bodies, applies gravity and ground collision, resolves sphere collisions, and renders the bodies in a 3D scene.

## Features

- Gravity and ground collision
- Sphere/sphere collision detection
- Collision overlap correction and impulse response
- Momentum updates
- Raylib 3D camera and scene rendering

## Requirements

- C++17-compatible compiler
- CMake 3.25 or newer
- pkg-config
- Raylib development package
- Unix Makefiles
- GDB (optional, for the included VS Code launch configuration)

## Build

Configure and build the debug preset:

```sh
cmake --preset debug
cmake --build --preset debug
```

Run the executable:

```sh
./build/debug/MyRaylibProject
```

For a release build:

```sh
cmake --preset release
cmake --build --preset release
./build/release/MyRaylibProject
```

## Controls

- **Escape:** release the cursor and lock the camera
- **Enter:** capture the cursor and unlock the camera
- **L:** toggle cursor/camera lock
- **End:** close the window

## Project Structure

- `src/main.cpp`: Raylib window, camera, input, and rendering
- `src/physics.h`: physics data structures and interfaces
- `src/physics.cpp`: gravity, motion, and collision implementation
- `CMakeLists.txt`: CMake build configuration
- `CMakePresets.json`: debug and release presets

## License

No license has been specified for this repository. Add a license if you intend to permit others to reuse or distribute the project.
