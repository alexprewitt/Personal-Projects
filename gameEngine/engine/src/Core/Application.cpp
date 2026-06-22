// =============================================================================
// File: Application.cpp
// System: Core
// =============================================================================
// Implements the main loop: poll input -> update time -> game update -> render.
// This is the spine of the engine — read this file first to understand flow.
// =============================================================================

#include "engine/Core/Application.h"

#include "engine/Core/Log.h"
#include "engine/Core/Time.h"
#include "engine/Input/InputManager.h"

#include <SDL.h>

namespace engine {

Application::Application(std::string name, int width, int height)
    : m_name(std::move(name))
    , m_width(width)
    , m_height(height)
    , m_context(std::make_unique<EngineContext>()) {}

Application::~Application() = default;

int Application::Run() {
    LE_LOG_INFO("Starting application: " + m_name);

    if (!m_context->Initialize(m_name, m_width, m_height)) {
        LE_LOG_ERROR("Engine initialization failed.");
        return 1;
    }

    if (!OnInitialize()) {
        LE_LOG_ERROR("Application OnInitialize failed.");
        m_context->Shutdown();
        return 1;
    }

    LE_LOG_INFO("Entering main loop.");

    while (m_context->IsRunning()) {
        ProcessEngineEvents();

        if (!m_context->IsRunning()) {
            break;
        }

        // Frame timing — must happen before Update so deltaTime is current.
        Time::Tick();
        const float dt = Time::DeltaTime();

        m_context->BeginFrame();

        // Variable timestep update (gameplay, animation, camera).
        OnUpdate(dt);

        // Render pass — game draws through OnRender hook.
        OnRender();

        m_context->EndFrame();
    }

    LE_LOG_INFO("Shutting down.");
    OnShutdown();
    m_context->Shutdown();

    return 0;
}

void Application::ProcessEngineEvents() {
    auto& input = m_context->GetInput();
    input.BeginFrame();
    input.PollEvents();

    if (input.WindowShouldClose()) {
        m_context->RequestQuit();
    }

    if (input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
        m_context->RequestQuit();
    }
}

} // namespace engine
