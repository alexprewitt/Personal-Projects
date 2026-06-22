#pragma once

// =============================================================================
// File: EngineContext.h
// System: Core
// =============================================================================
// Owns engine-wide subsystems that the sandbox/game layer accesses through a
// single pointer: window, renderer, input, and resource manager.
//
// Application creates and initializes EngineContext; derived game classes
// receive it via GetContext().
//
// When to edit: Register new global engine services here (audio, physics, etc.)
// === EXTENSION POINT: register new engine systems here ===
// =============================================================================

#include <memory>
#include <string>

struct SDL_Window;

namespace engine {

class Renderer;
class InputManager;
class ResourceManager;

class EngineContext {
public:
    EngineContext();
    ~EngineContext();

    EngineContext(const EngineContext&) = delete;
    EngineContext& operator=(const EngineContext&) = delete;

    // Bootstrap SDL window + OpenGL context, then renderer and input.
    bool Initialize(const std::string& windowTitle, int width, int height);
    void Shutdown();

    void BeginFrame();
    void EndFrame();

    bool IsRunning() const { return m_running; }
    void RequestQuit() { m_running = false; }

    SDL_Window* GetWindow() const { return m_window; }
    Renderer& GetRenderer();
    InputManager& GetInput();
    ResourceManager& GetResources();

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    bool InitSDL(const std::string& windowTitle, int width, int height);
    bool InitOpenGL();

    SDL_Window* m_window = nullptr;
    void* m_glContext = nullptr;

    int m_width = 1280;
    int m_height = 720;
    bool m_running = false;

    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<InputManager> m_input;
    std::unique_ptr<ResourceManager> m_resources;
};

} // namespace engine
