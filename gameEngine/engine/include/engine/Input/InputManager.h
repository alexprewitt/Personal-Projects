#pragma once

// =============================================================================
// File: InputManager.h
// System: Input
// =============================================================================
// Wraps SDL keyboard/mouse so game code never calls SDL directly.
// Supports held / pressed / released edge detection per frame.
//
// When to edit: Add gamepad support, action maps, or input rebinding.
// === MODIFY HERE to change default input behavior ===
// =============================================================================

#include <SDL.h>

#include <array>

namespace engine {

class InputManager {
public:
    explicit InputManager(SDL_Window* window);

    // Call once at start of frame (before PollEvents in Application).
    void BeginFrame();

    // Pump SDL event queue; updates internal key/mouse state.
    void PollEvents();

    bool IsKeyDown(SDL_Scancode key) const;
    bool IsKeyPressed(SDL_Scancode key) const;
    bool IsKeyReleased(SDL_Scancode key) const;

    // Mouse delta since last frame (relative mode when captured).
    float GetMouseDeltaX() const { return m_mouseDeltaX; }
    float GetMouseDeltaY() const { return m_mouseDeltaY; }

    void SetMouseCaptured(bool captured);
    bool IsMouseCaptured() const { return m_mouseCaptured; }

    bool WindowShouldClose() const { return m_quitRequested; }

private:
    static constexpr int kKeyCount = SDL_NUM_SCANCODES;

    SDL_Window* m_window = nullptr;
    std::array<bool, kKeyCount> m_keysCurrent{};
    std::array<bool, kKeyCount> m_keysPrevious{};

    float m_mouseDeltaX = 0.0f;
    float m_mouseDeltaY = 0.0f;
    bool m_mouseCaptured = false;
    bool m_quitRequested = false;
};

} // namespace engine
