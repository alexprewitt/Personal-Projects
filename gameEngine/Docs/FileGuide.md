# File Guide

Folder-by-folder map of the project. Use this to decide **what to edit** vs **what to read carefully**.

Legend:
- 🔒 **Core** — edit with care; many systems depend on it
- 🔧 **Extension** — intended modification point
- 🎮 **Game** — hack freely

---

## Root

| File | Purpose |
|------|---------|
| `CMakeLists.txt` | 🔒 Root build, FetchContent deps, asset copy |
| `README.md` | Project overview and build instructions |
| `.gitignore` | Ignores build artifacts |

---

## `assets/`

Runtime data loaded by the engine. Copied to `build/assets/` on compile.

| Path | Purpose |
|------|---------|
| `assets/shaders/basic.vert` | 🔧 Default vertex shader (MVP + normals) |
| `assets/shaders/basic.frag` | 🔧 Default fragment shader (color/texture) |
| `assets/textures/` | 🔧 Drop PNG/JPG textures here (optional) |

**Edit when:** changing default rendering appearance or adding shader files.

---

## `engine/include/engine/` + `engine/src/`

### Core (`Core/`)

| File | System | Edit? |
|------|--------|-------|
| `Application.h/.cpp` | 🔒 Main loop, virtual hooks for game | Extend hooks, not loop order (until you know why) |
| `EngineContext.h/.cpp` | 🔒 SDL + GL init, subsystem ownership | 🔧 EXTENSION POINT for new global systems |
| `Time.h/.cpp` | 🔒 Delta time | Add fixed timestep here |
| `Log.h/.cpp` | 🔒 Logging | Add categories, file output |
| `Assert.h` | 🔒 Debug asserts | Rarely |

**Start tracing:** `Application.cpp` → `EngineContext.cpp`

### Input (`Input/`)

| File | System | Edit? |
|------|--------|-------|
| `InputManager.h/.cpp` | Keyboard/mouse abstraction | 🔧 Add gamepad, action maps |

### Render (`Render/`)

| File | System | Edit? |
|------|--------|-------|
| `Renderer.h/.cpp` | Frame clear + scene draw | 🔧 Add render passes, sorting |
| `Shader.h/.cpp` | GLSL compile/link/uniforms | Extend uniform helpers |
| `Mesh.h/.cpp` | VAO/VBO/EBO, primitives | 🔧 SAFE TO EXPAND: new primitives |
| `Camera.h/.cpp` | Fly camera + projection | 🔧 MODIFY for camera styles |
| `Texture.h/.cpp` | 2D textures | Add render targets later |

**Start tracing:** `Renderer::RenderScene` → `Mesh::Draw`

### Scene (`Scene/`)

| File | System | Edit? |
|------|--------|-------|
| `Transform.h` | Position/rotation/scale → model matrix | Add hierarchy later |
| `Entity.h/.cpp` | Scene object | 🔧 EXTENSION POINT: new properties |
| `Scene.h/.cpp` | Entity container + Update | Add layers, serialization |

### Assets (`Assets/`)

| File | System | Edit? |
|------|--------|-------|
| `ResourceManager.h/.cpp` | Shader/texture/mesh cache | 🔧 FUTURE: OBJ loading attaches here |

---

## `sandbox/`

| File | System | Edit? |
|------|--------|-------|
| `src/main.cpp` | 🎮 Entry point | Point at your Application |
| `SandboxApplication.h/.cpp` | 🎮 Demo app | 🔧 Camera controls, render hooks |
| `SandboxScene.h/.cpp` | 🎮 World setup | 🔧 MODIFY: spawn objects here |

**This is your playground.** Duplicate `sandbox/` for a new game.

---

## `external/stb/`

| File | Purpose |
|------|---------|
| `stb_image.h` | Header-only image loader (used by `Texture.cpp`) |

---

## Quick reference: "I want to change X"

| Goal | File(s) |
|------|---------|
| Add object to scene | `sandbox/src/SandboxScene.cpp` |
| Change camera speed/controls | `sandbox/src/SandboxApplication.cpp` |
| Change clear color / GL state | `engine/src/Render/Renderer.cpp` |
| Add mesh primitive | `engine/src/Render/Mesh.cpp` + `ResourceManager.cpp` |
| Add shader | `assets/shaders/` + load in sandbox |
| Change main loop | `engine/src/Core/Application.cpp` |
| Add engine subsystem | `EngineContext.h/.cpp` |
| Change vertex layout | `Mesh.h`, `basic.vert`, all mesh builders |

---

## Dependency graph (simplified)

```
main
 └── SandboxApplication (extends Application)
       ├── EngineContext
       │     ├── Renderer
       │     ├── InputManager
       │     └── ResourceManager
       ├── Scene → Entity[] → Mesh, Texture, Transform
       ├── Camera
       └── Shader (via ResourceManager)
```

---

## Files you should NOT need to touch early

- `CMakeLists.txt` files (unless adding source files)
- `Assert.h`, `Log.cpp` (unless debugging infrastructure)
- `Time.cpp` (unless adding fixed timestep)

---

## Related docs

- [Architecture.md](Architecture.md)
- [HowToModify.md](HowToModify.md)
