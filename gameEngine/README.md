# LearnEngine

A small, well-documented **3D renderer / engine starter template** for learning how real-time graphics and engine architecture fit together. This is not a production game engine — it is a **labeled machine** you can open in Cursor, read, modify, and grow.

## What this is

- A **3D renderer playground** with working OpenGL drawing
- A **starter engine architecture** (core loop, input, scene, render, assets)
- A **sandbox demo** showing how game code consumes the engine
- A **learning project** with three layers of documentation (root docs, `/Docs`, in-code comments)

## Tech stack (and why)

| Choice | Role |
|--------|------|
| **C++17** | Industry-standard engine language; teaches memory, performance, and graphics API usage |
| **CMake** | Portable build system used by most C++ engines |
| **SDL2** | Window creation, input, OpenGL context |
| **OpenGL 3.3 Core** | Widely taught, explicit pipeline, great for learning |
| **GLAD** | Loads OpenGL function pointers cross-platform |
| **glm** | Header-only math (vectors, matrices) |
| **stb_image** | Simple texture loading from disk |
| **nlohmann/json** | Ready for scene/config serialization (Phase 6) |

### C++ + SDL2 + OpenGL vs C# + OpenTK

| | **C++ + SDL2 + OpenGL** | **C# + OpenTK** |
|---|-------------------------|-----------------|
| Industry relevance | Used in AAA engines, graphics programming jobs | Great for tools, indie prototypes, Unity-adjacent work |
| Learning graphics | Forces you to see the full pipeline (context, buffers, shaders) | Slightly more abstracted; still good but less "engine hire" signal |
| Control & modifiability | Full control over memory, render passes, asset lifetime | Faster iteration, GC, less boilerplate |
| Ecosystem | glm, stb, ImGui, Bullet, etc. | NuGet, .NET libraries |
| Build complexity | CMake + dependencies | `dotnet run` simplicity |

**Chosen stack: C++ + SDL2 + OpenGL** — best fit for a serious but learnable renderer template that teaches engine architecture the way most graphics roles expect.

## Current features

- Application bootstrap and main loop with delta time
- SDL2 window + OpenGL 3.3 Core context
- Input manager (keyboard + mouse, relative mouse capture)
- Shader loading/compilation with error logging
- Mesh abstraction (VAO/VBO/EBO) with cube, plane, grid primitives
- Fly camera (WASD + mouse look)
- Scene + Entity model with transforms
- Resource manager for shaders, textures, meshes
- Basic textured + colored rendering
- Sandbox scene with multiple cubes, ground, grid, rotating object

## Project layout

```
gameEngine/
├── CMakeLists.txt          # Root build + FetchContent dependencies
├── README.md               # You are here
├── Docs/                   # Architecture guides
├── assets/                 # Shaders, textures (copied to build dir)
│   └── shaders/
├── engine/                 # Reusable engine library
│   ├── include/engine/
│   └── src/
└── sandbox/                # Demo game layer (your playground)
    ├── include/sandbox/
    └── src/
```

### Engine vs Sandbox

| **Engine** (`engine/`) | **Sandbox** (`sandbox/`) |
|------------------------|--------------------------|
| Window, GL, input, render, scene, assets | Demo app that *uses* the engine |
| Should stay generic and reusable | Safe to hack, duplicate, replace |
| `Application`, `Renderer`, `Scene` | `SandboxApplication`, `SandboxScene` |

**Start reading here:**

1. `sandbox/src/main.cpp` — entry point
2. `engine/src/Core/Application.cpp` — main loop
3. `engine/src/Core/EngineContext.cpp` — SDL + OpenGL init
4. `sandbox/src/SandboxScene.cpp` — demo world setup
5. `engine/src/Render/Renderer.cpp` — draw path

## Build and run

### Prerequisites

- **CMake 3.20+**
- **C++17 compiler** (MSVC 2019+, GCC 10+, or Clang 12+)
- **Git** (CMake FetchContent clones dependencies)
- **OpenGL 3.3+** capable GPU/drivers

### Windows (Visual Studio)

```powershell
cd gameEngine
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
.\Release\LearnEngineSandbox.exe
```

### Windows (Ninja + MSVC)

```powershell
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release
ninja
.\LearnEngineSandbox.exe
```

### Linux

```bash
sudo apt install build-essential cmake git libgl1-mesa-dev
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./LearnEngineSandbox
```

> **Assets path:** CMake copies `assets/` into the build directory and defines `LEARNENGINE_ASSETS_DIR` so shaders load reliably. Run the executable from the build folder (or use the VS working directory already set in CMake).

## Controls (sandbox)

| Input | Action |
|-------|--------|
| **Space** or **Enter** | Capture mouse for look |
| **W / A / S / D** | Move forward / left / back / right |
| **E / Q** | Move up / down |
| **Mouse** | Look (when captured) |
| **Esc** | Quit |

## Render pipeline (high level)

```
OnRender()
  └─ Renderer::BeginFrame()          → clear color + depth
  └─ Renderer::RenderScene()
       └─ for each active Entity with Mesh:
            ├─ model = entity.transform.GetModelMatrix()
            ├─ upload uModel, uView, uProjection, uColor, uTexture
            └─ mesh.Draw()
  └─ Renderer::EndFrame()
  └─ SDL_GL_SwapWindow()
```

See [Docs/Architecture.md](Docs/Architecture.md) for the full walkthrough.

## Recommended next steps

1. Read `/Docs/FileGuide.md` and trace one frame in the debugger
2. Add a new cube in `SandboxScene.cpp`
3. Change `assets/shaders/basic.frag` and re-run
4. Follow [Docs/HowToModify.md](Docs/HowToModify.md) to add a texture from disk
5. Work through [Docs/Roadmap.md](Docs/Roadmap.md) Phase 1 → Phase 2 (lighting)

## License

Use freely for learning and personal projects. Third-party libraries retain their own licenses (SDL2, glm, stb, etc.).
