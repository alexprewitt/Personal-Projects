# How To Modify — Workshop Manual

Practical recipes for extending LearnEngine. Each section tells you **where** to edit and **what** to watch out for.

---

## How to add a new 3D object to the scene

1. Open `sandbox/src/SandboxScene.cpp`
2. Inside `SandboxScene::Populate`, after existing entities:

```cpp
if (engine::Entity* myObj = scene.CreateEntity("MyObject")) {
    myObj->SetMesh(resources.GetMesh("cube"));
    myObj->SetColor(glm::vec3(1.0f, 0.5f, 0.0f));
    myObj->GetTransform().position = glm::vec3(5.0f, 0.5f, 0.0f);
    myObj->GetTransform().scale = glm::vec3(2.0f, 1.0f, 1.0f);
}
```

3. Rebuild and run.

**Tip:** Use distinct names — they help future debug UI and logging.

---

## How to add a new shader

1. Create `assets/shaders/myshader.vert` and `assets/shaders/myshader.frag`
2. Match vertex attributes to `Mesh` layout (locations 0, 1, 2)
3. Load in `SandboxApplication::OnInitialize`:

```cpp
m_shader = resources.LoadShader("myshader", "shaders/myshader.vert", "shaders/myshader.frag");
```

4. Or keep multiple shaders and select per entity later (Roadmap Phase 4: materials)

**Gotcha:** After editing shader files, rebuild is not required — just re-run. Shader is loaded once at startup; restart the app to pick up changes.

---

## How to add a texture

### From disk (PNG/JPG)

1. Place file in `assets/textures/wood.png`
2. In `SandboxScene.cpp`:

```cpp
auto wood = resources.LoadTexture("wood", "textures/wood.png");
entity->SetTexture(wood);
entity->SetColor(glm::vec3(1.0f)); // white = show texture as-is
```

3. Ensure fragment shader uses `uUseTexture` (already wired in `basic.frag`)

### Procedural (no file)

See `ResourceManager::CreateCheckerboardTexture` for the pattern.

---

## How to add a new mesh type

1. Add static factory in `engine/src/Render/Mesh.cpp`:

```cpp
Mesh Mesh::CreateSphere(float radius, int segments) { /* ... */ }
```

2. Register name in `ResourceManager::GetMesh`:

```cpp
else if (name == "sphere") {
    mesh = std::make_shared<Mesh>(Mesh::CreateSphere(1.0f, 16));
}
```

3. Use `resources.GetMesh("sphere")` in sandbox

**Marker in code:** `=== SAFE TO EXPAND: add more primitive mesh builders here ===`

---

## How to add a new entity property

Example: add `bool castShadow` for future lighting.

1. Add field + getter/setter in `Entity.h`
2. Use it in `Entity::Update` or pass to renderer later
3. In `Renderer::RenderScene`, upload as uniform when lighting exists

**Marker:** `=== EXTENSION POINT: add new per-object properties here ===`

---

## How to create a new scene

1. Create `sandbox/src/MyLevelScene.cpp` with a static `Populate` function (copy `SandboxScene` pattern)
2. In your Application's `OnInitialize`, call your populate function instead
3. Optionally swap scenes at runtime:

```cpp
m_scene = engine::Scene("Level2");
MyLevelScene::Populate(m_scene, resources);
```

**Future:** JSON scene files loaded by ResourceManager (Roadmap Phase 6)

---

## How to modify camera movement

Edit `sandbox/src/SandboxApplication.cpp` → `UpdateCamera`:

- Change speed: last argument to `ProcessKeyboard` (default `6.0f`)
- Change mouse sensitivity: third arg to `ProcessMouseMovement` (default `0.12f`)
- Add sprint: multiply speed when Shift held

For orbit/third-person cameras, replace or wrap `engine::Camera` in `engine/Render/Camera.cpp`.

**Marker:** `=== MODIFY HERE to change sandbox camera movement ===`

---

## How to add a simple lighting system later

Suggested approach (Phase 2):

1. Add `Light` struct or component (direction, color, ambient)
2. Pass light data to shader uniforms in `Renderer::RenderScene`
3. Update `basic.frag`:

```glsl
// use vWorldNormal + light direction → diffuse
```

4. **Plug-in point:** `Renderer::RenderScene` before draw loop, and `basic.frag`

**Marker in frag shader:** `=== FUTURE UPGRADE: add lighting calculations ===`

---

## How to add model loading later

1. Create `engine/src/Assets/ObjLoader.cpp` (or use tinyobjloader)
2. Parse OBJ → `std::vector<Vertex>` + indices
3. Call `mesh.Upload(vertices, indices)`
4. Cache in `ResourceManager::LoadMesh("models/crate.obj")`

**Plug-in point:** `ResourceManager.cpp` — `=== FUTURE UPGRADE: model loading pipeline ===`

Do **not** load OBJ files inside sandbox code.

---

## How to add collision later

1. Add `Collider` component (AABB or sphere) on `Entity`
2. Create `CollisionSystem` that iterates entities each `OnUpdate`
3. Keep collision separate from rendering — same entity can have mesh + collider

**Start in sandbox** as a simple function; move to `engine/Physics/` when reusable.

---

## How to add UI later

Options:

| Approach | When |
|----------|------|
| **Dear ImGui** | Debug tools, editor panels — fastest win |
| **Custom OpenGL quads** | Learn UI rendering |
| **HTML overlay** | If you add a web view (overkill here) |

Hook ImGui between `BeginFrame` and `RenderScene` in `OnRender`.

---

## How to add audio later

1. Add SDL_mixer or miniaudio
2. Create `engine/Audio/AudioManager`
3. Register in `EngineContext` at EXTENSION POINT
4. Play sounds from sandbox `OnUpdate` on events

---

## How to add an editor / inspector later

1. Add ImGui to CMake FetchContent
2. In `OnRender`, after 3D pass, draw panels:
   - Entity list from `scene.GetEntities()`
   - Selected entity transform sliders
3. Optional: gizmos with ImGuizmo

**Data flow:** Editor modifies `Entity` transforms directly → same render path picks them up.

---

## How to add a new engine system globally

1. Create `engine/include/engine/MySystem/MySystem.h`
2. Add `std::unique_ptr<MySystem>` to `EngineContext`
3. Initialize in `EngineContext::Initialize`, expose getter
4. Access from sandbox via `GetContext().GetMySystem()`

**Marker:** `=== EXTENSION POINT: register new engine systems here ===`

---

## Common gotchas

| Problem | Cause | Fix |
|---------|-------|-----|
| Black screen | Shader compile failed | Check console for `[ERROR] Shader compile` |
| Pink/missing texture | Wrong path | Verify `assets/` copied to build dir |
| Mouse doesn't look | Not captured | Press Space or Enter |
| Z-fighting on grid | Coplanar surfaces | Offset Y slightly (see Grid entity) |
| Nothing draws | Entity inactive or no mesh | Check `SetMesh` and `IsActive` |

---

## Related docs

- [Architecture.md](Architecture.md)
- [Roadmap.md](Roadmap.md)
