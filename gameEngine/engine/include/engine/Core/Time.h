#pragma once

// =============================================================================
// File: Time.h
// System: Core
// =============================================================================
// Tracks frame delta time and elapsed time since startup. The main loop calls
// Tick() once per frame; gameplay and animation systems read DeltaTime().
//
// When to edit: Add fixed timestep accumulator or time scaling (slow-mo).
// =============================================================================

namespace engine {

class Time {
public:
    // Call once at the start of each frame (after SDL_Delay/poll if any).
    static void Tick();

    static float DeltaTime();      // Seconds since last frame
    static float TotalTime();      // Seconds since first Tick()
    static float UnscaledDeltaTime();

    // === EXTENSION POINT: fixed timestep for physics ========================
    static float FixedDeltaTime();
    static void SetFixedDeltaTime(float seconds);

private:
    static float s_deltaTime;
    static float s_totalTime;
    static float s_fixedDeltaTime;
    static double s_lastFrameSeconds;
    static bool s_initialized;
};

} // namespace engine
