// =============================================================================
// File: InputManager.cpp
// System: Input
// =============================================================================

#include "engine/Input/InputManager.h"

namespace engine {

InputManager::InputManager(SDL_Window* window)
    : m_window(window) {}

void InputManager::BeginFrame() {
    m_keysPrevious = m_keysCurrent;
    m_mouseDeltaX = 0.0f;
    m_mouseDeltaY = 0.0f;
}

void InputManager::PollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                m_quitRequested = true;
                break;

            case SDL_KEYDOWN:
                if (event.key.repeat == 0) {
                    m_keysCurrent[event.key.keysym.scancode] = true;
                }
                break;

            case SDL_KEYUP:
                m_keysCurrent[event.key.keysym.scancode] = false;
                break;

            case SDL_MOUSEMOTION:
                m_mouseDeltaX += static_cast<float>(event.motion.xrel);
                m_mouseDeltaY += static_cast<float>(event.motion.yrel);
                break;

            case SDL_WINDOWEVENT:
                if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST && m_mouseCaptured) {
                    SetMouseCaptured(false);
                }
                break;

            default:
                break;
        }
    }
}

bool InputManager::IsKeyDown(SDL_Scancode key) const {
    return m_keysCurrent[key];
}

bool InputManager::IsKeyPressed(SDL_Scancode key) const {
    return m_keysCurrent[key] && !m_keysPrevious[key];
}

bool InputManager::IsKeyReleased(SDL_Scancode key) const {
    return !m_keysCurrent[key] && m_keysPrevious[key];
}

void InputManager::SetMouseCaptured(bool captured) {
    m_mouseCaptured = captured;
    SDL_SetRelativeMouseMode(captured ? SDL_TRUE : SDL_FALSE);
    if (captured) {
        m_mouseDeltaX = 0.0f;
        m_mouseDeltaY = 0.0f;
    }
}

} // namespace engine
