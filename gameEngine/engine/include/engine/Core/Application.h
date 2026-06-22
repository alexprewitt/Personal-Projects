#pragma once

// =============================================================================
// File: Application.h
// System: Core
// =============================================================================
// Base application class — defines the engine boot / main loop / shutdown flow.
// Sandbox games inherit from Application and override OnInitialize, OnUpdate,
// OnRender, and OnShutdown.
//
// Trace the lifecycle:
//   Run() -> EngineContext::Initialize -> OnInitialize -> loop(Update/Render) -> OnShutdown
//
// When to edit: Add global event dispatch, fixed update pass, or multi-window support.
// =============================================================================

#include "engine/Core/EngineContext.h"

#include <memory>
#include <string>

namespace engine {

class Application {
public:
    Application(std::string name, int width = 1280, int height = 720);
    virtual ~Application();

    // Entry point called from main(). Returns process exit code.
    int Run();

protected:
    EngineContext& GetContext() { return *m_context; }
    const std::string& GetName() const { return m_name; }

    // === EXTENSION POINT: override in SandboxApplication ====================
    virtual bool OnInitialize() { return true; }
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}
    virtual void OnShutdown() {}

private:
    void ProcessEngineEvents();

    std::string m_name;
    int m_width;
    int m_height;
    std::unique_ptr<EngineContext> m_context;
};

} // namespace engine
