# Architecture Guide

An internal-style technical guide for understanding how LearnEngine is put together. Read this after skimming the README and before diving into source files.

---

## Engine overview

LearnEngine splits into two layers:

```
┌─────────────────────────────────────────────┐
│  SANDBOX / GAME  (sandbox/)                 │
│  SandboxApplication, SandboxScene           │
│  "What exists in the world?"                │
└──────────────────┬──────────────────────────┘
                   │ uses
┌──────────────────▼──────────────────────────┐
│  ENGINE  (engine/)                          │
│  Application, EngineContext, Input,         │
│  Renderer, Scene, Entity, ResourceManager   │
│  "How does the machine run?"                │
└─────────────────────────────────────────────┘
```

The engine never knows about "red cubes" or "spinners." The sandbox creates entities and passes them to the renderer.

---

## Frame lifecycle

Every frame follows this order (see `Application::Run`):

```
1. ProcessEngineEvents()
      InputManager::BeginFrame()
      InputManager::PollEvents()
      ESC / quit handling

2. Time::Tick()
      Compute deltaTime for this frame

3. EngineContext::BeginFrame()
      Renderer::BeginFrame() → glClear

4. OnUpdate(deltaTime)          ← SANDBOX / game logic
      Camera movement
      Scene::Update() → Entity::Update() per object

5. OnRender()                   ← SANDBOX triggers draw
      Renderer::RenderScene(scene, camera, shader)

6. EngineContext::EndFrame()
      Renderer::EndFrame()
      SDL_GL_SwapWindow()
```

### Boot sequence (first frame only)

```
main()
  → SandboxApplication::Run()
      → EngineContext::Initialize()
           → SDL_Init, CreateWindow, CreateGLContext
           → gladLoadGL()
           → Renderer::Initialize()
           → InputManager, ResourceManager created
      → OnInitialize()
           → Load shaders, populate scene, setup camera
      → [main loop]
```

### Shutdown sequence

```
OnShutdown()        ← sandbox cleanup hooks
EngineContext::Shutdown()
  → destroy renderer, GL context, SDL window
  → SDL_Quit()
```

---

## Renderer overview

The renderer is intentionally small — one forward pass, no deferred shading.

| Responsibility | Class / file |
|----------------|--------------|
| GL state (depth, cull, viewport) | `Renderer::ConfigureGLState` |
| Frame clear | `Renderer::BeginFrame` |
| Scene drawing | `Renderer::RenderScene` |
| Shader compilation | `Shader` |
| GPU geometry | `Mesh` |
| Image data | `Texture` |

### OpenGL state assumptions

- **Depth test:** ON (`GL_LESS`)
- **Face culling:** BACK faces culled
- **Shader:** single active program per scene pass (`basic` shader in sandbox)
- **Vertex layout:** position + normal + UV (see `Mesh::Upload`)

---

## Scene / entity overview

We use **Scene + Entity OOP**, not a full ECS. Each entity is a self-contained object:

```
Entity
├── name
├── Transform (position, rotation, scale)
├── shared_ptr<Mesh>      optional
├── shared_ptr<Texture>   optional
├── color (vec3)
├── active flag
└── spinSpeed (demo helper)
```

`Scene` owns `vector<unique_ptr<Entity>>` and exposes stable `Entity*` pointers for rendering.

**Why not ECS here?** For learning, a flat entity list makes the update/render path obvious. You can migrate to ECS later (Roadmap Phase 10+) once you understand the data flow.

---

## How the camera works

`Camera` stores:

- **Position** in world space
- **Yaw / pitch** (degrees) → forward vector
- **Projection** matrix (perspective)

Each frame the sandbox:

1. Reads WASD + EQ from `InputManager`
2. Calls `Camera::ProcessKeyboard` → moves along `front` / `right` / `worldUp`
3. Calls `Camera::ProcessMouseMovement` when mouse is captured
4. Passes camera to `Renderer::RenderScene`, which uploads `uView` and `uProjection`

View matrix: `glm::lookAt(position, position + front, up)`

---

## How shaders, meshes, and assets connect

```
ResourceManager
├── LoadShader("basic", "shaders/basic.vert", "shaders/basic.frag")
│     └── Shader (GPU program)
├── GetMesh("cube")
│     └── Mesh (VAO/VBO/EBO on GPU)
└── CreateCheckerboardTexture("checker")
      └── Texture (GL texture id)

SandboxScene::Populate()
  └── scene.CreateEntity(...) → entity.SetMesh(...) / SetTexture(...)

Renderer::RenderScene()
  └── shader.SetMat4("uModel", entity.transform.GetModelMatrix())
  └── mesh.Draw()
```

**Rule:** Disk I/O and GPU upload happen in `ResourceManager`, `Shader`, `Mesh`, and `Texture` — not scattered in sandbox code.

---

## Engine vs Game / Sandbox

| Put in **Engine** | Put in **Sandbox / Game** |
|-------------------|---------------------------|
| Window, GL context, main loop | Scene composition (which objects exist) |
| Input abstraction | Control schemes, gameplay input mapping |
| Generic Renderer, Shader, Mesh | Level layout, game rules |
| Scene, Entity, Transform | Entity behavior beyond generic Update |
| ResourceManager | Which assets this game loads |

If you start a new project, **copy `sandbox/`** and keep `engine/` unchanged.

---

## From entity to draw call

This is the most important path to understand:

```
1. SandboxScene creates Entity "RedCube"
2. entity.SetMesh(cubeMesh) from ResourceManager cache
3. entity.transform.position = (-3, 0.5, -2)

--- each frame ---

4. Scene::Update → Entity::Update (optional animation)

5. SandboxApplication::OnRender
6. Renderer::RenderScene(scene, camera, shader)

7. For RedCube:
   a. model = transform.GetModelMatrix()
   b. shader.SetMat4("uModel", model)
   c. shader.SetMat4("uView", camera.GetViewMatrix())
   d. shader.SetMat4("uProjection", camera.GetProjectionMatrix())
   e. shader.SetVec3("uColor", entity.GetColor())
   f. mesh.Draw() → glDrawElements(...)

8. GPU vertex shader: gl_Position = P * V * M * position
9. Fragment shader: outputs color to framebuffer
10. SDL_GL_SwapWindow → visible on screen
```

---

## Where gameplay systems go later

| System | Suggested home |
|--------|----------------|
| Physics | `engine/Physics/` + sandbox systems |
| Collision | Components on Entity or separate CollisionWorld |
| AI | Sandbox or `engine/AI/` if reusable |
| Audio | `engine/Audio/AudioManager` in EngineContext |
| UI | `engine/UI/` or ImGui layer in sandbox |
| Scripting | Sandbox-facing API wrapping Scene/Entity |

Register new global services in `EngineContext` at the marked **EXTENSION POINT**.

---

## Debugging hooks (future)

Comments throughout the code mark where you might add:

- **ImGui** debug panels (entity list, camera stats)
- **RenderDoc** capture markers
- ** Tracy / optick** profiler scopes in `Application::Run`
- ** File logger** in `Log.cpp`

---

## Related docs

- [FileGuide.md](FileGuide.md) — what each file does
- [HowToModify.md](HowToModify.md) — hands-on recipes
- [Roadmap.md](Roadmap.md) — evolution plan
