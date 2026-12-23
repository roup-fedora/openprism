# openPrism

A small OpenGL 3.3 Core renderer written in C++23 from scratch.

## What's in it

- **GLFW** — windowing and input
- **GLAD** — OpenGL function loader
- **GLM** — math (vectors, matrices, transforms)
- **CMake** — cross-compiler build setup (MinGW GCC / MSVC / Clang)
- **Camera** — first-person WASD + QE, mouse look (yaw/pitch, pitch clamped)
- **Shader** — RAII GLSL loader/compiler with error reporting
- **Mesh** — external `.verts` text format read via `fopen`/`fclose`

## Current state

Renders a spinning multicolored cube with depth testing and vsync, viewed through a movable camera. Mouse is captured (`GLFW_CURSOR_DISABLED`); **Esc** closes the window.

Controls:
- **W/A/S/D** — move
- **Q/E** — down / up
- **Shift / Ctrl** — faster / slower
- **Mouse** — look around

## Build

Requires CMake 3.24+ and a compiler that is compliant to the `C++23` standard, i.e., 23rd standard for the `C++` language. (GCC 13+, Clang 17+, or MSVC 2022).

```bash
cmake -S . -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug --target openPrism
```
## Extra information

- For more queries about licensing, see [LICENCE.md](LICENCE.md)

- To use `compile_commands.json` with terminal editors (Neovim/Vim/Helix/Emacs + clangd), uncomment `set(CMAKE_EXPORT_COMPILE_COMMANDS ON)` in [CMakeLists.txt](CMakeLists.txt).