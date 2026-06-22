# Engine Roadmap

A suggested evolution path from this starter template toward a fuller engine. Each phase builds on the previous without requiring a rewrite.

---

## Phase 1: Cleaner renderer + more primitives

**Goal:** Solidify the rendering foundation.

- [ ] Add sphere, cylinder, cone mesh builders
- [ ] Wireframe debug draw mode toggle
- [ ] Window resize → update camera aspect + viewport
- [ ] Render stats overlay (draw calls, FPS) via ImGui or console
- [ ] Depth-only debug visualization

**Key files:** `Mesh.cpp`, `Renderer.cpp`, `SandboxApplication.cpp`

---

## Phase 2: Lighting

**Goal:** Move from flat shading to diffuse (+ optional specular).

- [ ] Directional light struct (direction, color, intensity)
- [ ] Ambient + diffuse in `basic.frag` using `vWorldNormal`
- [ ] Optional: point light with distance falloff
- [ ] Normal matrix already exported from vertex shader — use it

**Key files:** `basic.frag`, `Renderer::RenderScene`, new `Light.h`

---

## Phase 3: Model loading

**Goal:** Load external geometry (OBJ/glTF).

- [ ] OBJ loader → `Mesh::Upload`
- [ ] `ResourceManager::LoadModel(path)`
- [ ] Place imported models in sandbox scene
- [ ] Optional: glTF via tinygltf for PBR prep

**Key files:** `ResourceManager.cpp`, new `ObjLoader.cpp`

---

## Phase 4: Materials

**Goal:** Decouple shader/uniform sets from raw entities.

- [ ] `Material` class: shader + uniform defaults + texture slots
- [ ] Entities reference `Material` instead of color-only
- [ ] Multiple materials in one scene (unlit, diffuse, textured)

**Key files:** new `Material.h`, `Entity.h`, `Renderer.cpp`

---

## Phase 5: Collision / physics integration

**Goal:** Objects exist in physical space, not just visually.

- [ ] AABB/sphere colliders on entities
- [ ] Simple sweep or overlap tests in sandbox
- [ ] Optional: integrate Bullet or Jolt for rigid bodies
- [ ] Fixed timestep in `Time` for physics stability

**Key files:** `Time.cpp`, new `Physics/` folder, sandbox systems

---

## Phase 6: Scene serialization

**Goal:** Save/load scenes without recompiling.

- [ ] JSON scene format (nlohmann/json already in CMake)
- [ ] Serialize entity name, transform, mesh key, color, texture path
- [ ] `Scene::LoadFromFile` / `SaveToFile`
- [ ] Hot-reload scene in dev builds

**Key files:** `Scene.cpp`, `assets/scenes/sandbox.json`

---

## Phase 7: Editor tooling

**Goal:** Inspect and edit the world in real time.

- [ ] Dear ImGui integration
- [ ] Entity hierarchy panel
- [ ] Transform gizmos (ImGuizmo)
- [ ] Shader hot-reload button
- [ ] Play/stop mode separation

**Key files:** new `editor/` target or sandbox ImGui layer

---

## Phase 8: Animation

**Goal:** Moving objects beyond simple spin helper.

- [ ] Skeletal animation (glTF skins)
- [ ] Or: keyframe animation on Transform
- [ ] Animation component + system updating bones or TRS tracks

**Key files:** new `Animation/` module, extends Phase 3 assets

---

## Phase 9: UI system

**Goal:** In-game menus and HUD.

- [ ] ImGui for debug + simple HUD, or
- [ ] Custom screen-space quad UI system
- [ ] Input routing: UI consumes clicks before game

**Key files:** `InputManager`, render pass after 3D

---

## Phase 10: Scripting layer

**Goal:** Gameplay without full recompile cycles.

- [ ] Lua (sol2) or C# (Mono) or visual scripting
- [ ] Script component on entities
- [ ] Bind Transform, input, spawn APIs

**Optional:** Migrate to lightweight ECS if entity count grows — only when OOP scene becomes limiting.

---

## Stretch goals

- PBR rendering pipeline
- Shadow mapping
- Post-processing (bloom, tone map)
- Multi-threaded resource loading
- Cross-platform Metal/Vulkan backends (bgfx, Magnum, or custom)

---

## How to use this roadmap

1. Complete one phase before jumping ahead (lighting before PBR)
2. Keep sandbox as proof scene for each feature
3. Update `/Docs/Architecture.md` when architecture changes
4. Tag commits by phase for easy reference

**You are here:** End of Phase 0 (starter template) → begin Phase 1 when ready.
