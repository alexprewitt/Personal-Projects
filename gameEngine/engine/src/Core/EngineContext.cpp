// =============================================================================
// File: EngineContext.cpp
// System: Core
// =============================================================================
// SDL window creation, OpenGL 3.3 Core context setup, and subsystem wiring.
// Gotcha: GLAD must load AFTER context is made current.
// =============================================================================

#include "engine/Core/EngineContext.h"

#include "engine/Assets/ResourceManager.h"
#include "engine/Core/Assert.h"
#include "engine/Core/Log.h"
#include "engine/Input/InputManager.h"
#include "engine/Render/Renderer.h"

#include <glad/gl.h>
#include <SDL.h>

namespace engine {

EngineContext::EngineContext() = default;

EngineContext::~EngineContext() {
    Shutdown();
}

bool EngineContext::Initialize(const std::string& windowTitle, int width, int height) {
    m_width = width;
    m_height = height;

    if (!InitSDL(windowTitle, width, height)) {
        return false;
    }

    if (!InitOpenGL()) {
        Shutdown();
        return false;
    }

    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->Initialize(width, height)) {
        Shutdown();
        return false;
    }

    m_input = std::make_unique<InputManager>(m_window);
    m_resources = std::make_unique<ResourceManager>();

    m_running = true;
    LE_LOG_INFO("EngineContext initialized (" + std::to_string(width) + "x" + std::to_string(height) + ").");
    return true;
}

bool EngineContext::InitSDL(const std::string& windowTitle, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        LE_LOG_ERROR(std::string("SDL_Init failed: ") + SDL_GetError());
        return false;
    }

    // Request OpenGL 3.3 Core — matches our shader #version 330 core
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    m_window = SDL_CreateWindow(
        windowTitle.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );

    if (!m_window) {
        LE_LOG_ERROR(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
        return false;
    }

    m_glContext = SDL_GL_CreateContext(m_window);
    if (!m_glContext) {
        LE_LOG_ERROR(std::string("SDL_GL_CreateContext failed: ") + SDL_GetError());
        return false;
    }

    SDL_GL_MakeCurrent(m_window, m_glContext);
    SDL_GL_SetSwapInterval(1); // vsync

    LE_LOG_INFO("SDL window and OpenGL context created.");
    return true;
}

bool EngineContext::InitOpenGL() {
    // Load OpenGL function pointers — MUST happen after context is current.
    const int version = gladLoadGL(static_cast<GLADloadfunc>(SDL_GL_GetProcAddress));
    if (version == 0) {
        LE_LOG_ERROR("Failed to initialize GLAD / OpenGL loader.");
        return false;
    }

    LE_LOG_INFO(std::string("OpenGL ") + reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    LE_LOG_INFO(std::string("Renderer: ") + reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    return true;
}

void EngineContext::BeginFrame() {
    if (m_renderer) {
        m_renderer->BeginFrame();
    }
}

void EngineContext::EndFrame() {
    if (m_renderer) {
        m_renderer->EndFrame();
    }

    SDL_GL_SwapWindow(m_window);
}

void EngineContext::Shutdown() {
    m_resources.reset();
    m_input.reset();

    if (m_renderer) {
        m_renderer->Shutdown();
        m_renderer.reset();
    }

    if (m_glContext) {
        SDL_GL_DeleteContext(m_glContext);
        m_glContext = nullptr;
    }

    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    SDL_Quit();
    m_running = false;
}

Renderer& EngineContext::GetRenderer() {
    LE_ASSERT(m_renderer != nullptr, "Renderer accessed before initialization.");
    return *m_renderer;
}

InputManager& EngineContext::GetInput() {
    LE_ASSERT(m_input != nullptr, "Input accessed before initialization.");
    return *m_input;
}

ResourceManager& EngineContext::GetResources() {
    LE_ASSERT(m_resources != nullptr, "ResourceManager accessed before initialization.");
    return *m_resources;
}

} // namespace engine
