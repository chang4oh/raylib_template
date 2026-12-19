# raylib Template

A C++ starter template for building interactive 3D applications with [raylib](https://www.raylib.com/) and [Dear ImGui](https://github.com/ocornut/imgui).

The included playground demonstrates 3D rendering, camera controls, object selection, and real-time editing through a graphical user interface.

## Features

- Free-moving 3D perspective camera
- Interactive object selection using ray casting and bounding-box collision detection
- Selection highlighting with contrasting colors
- Real-time editing of object position, size, and color
- Resizable window, vertical synchronization, and multisample anti-aliasing
- Automatic dependency setup using CMake's `FetchContent`

## Requirements

- CMake 4.2 or newer
- C++23-capable compiler
- Git
- Internet connection to fetch dependencies

### Dependencies

| Library | Purpose | Configured version |
| --- | --- | --- |
| [raylib](https://github.com/raysan5/raylib) | Graphics, window management, input, and camera | 6.0 |
| [Dear ImGui](https://github.com/ocornut/imgui) | Graphical user interface | `docking` branch |
| [rlImGui](https://github.com/raylib-extras/rlImGui) | raylib and Dear ImGui integration | `main` branch |

## Build and Run

```bash
git clone https://github.com/chang4oh/raylib_template.git
cd raylib_template
cmake -S . -B build
cmake --build build
```

**Windows (Git Bash)**

```bash
./build/playground.exe
```

**Linux / macOS**

```bash
./build/playground
```

Depending on your CMake generator, the executable may instead be located under `build/Debug/` or `build/Release/`.

## Controls

| Input | Action |
| --- | --- |
| Tab | Toggle free-camera movement |
| Left mouse click | Select a cube |
| Click selected cube or empty space | Deselect |
| Position, Size, and Color widgets | Edit the selected cube |
| Deselect button | Clear selection |
| Esc | Close the application |

## Project Structure

```text
raylib_template/
├── CMakeLists.txt  # Build configuration and dependency management
├── main.cpp        # Application, rendering, selection, and interface
├── .gitignore      # Git ignore rules
└── .idea/          # IDE project configuration
```

## Using the Template

1. Clone the repository.
2. Open the project in your preferred C++ development environment.
3. Modify `main.cpp` to implement your application.
4. Update the project and executable names in `CMakeLists.txt` as needed.

This template provides a starting point for 3D visualization, simulation, game development, and interactive graphics projects.
