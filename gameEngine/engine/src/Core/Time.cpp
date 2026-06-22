// =============================================================================
// File: Time.cpp
// System: Core
// =============================================================================

#include "engine/Core/Time.h"

#include <SDL.h>

namespace engine {

float Time::s_deltaTime = 0.0f;
float Time::s_totalTime = 0.0f;
float Time::s_fixedDeltaTime = 1.0f / 60.0f;
double Time::s_lastFrameSeconds = 0.0;
bool Time::s_initialized = false;

void Time::Tick() {
    const double now = SDL_GetPerformanceCounter() / static_cast<double>(SDL_GetPerformanceFrequency());

    if (!s_initialized) {
        s_lastFrameSeconds = now;
        s_initialized = true;
        s_deltaTime = 0.0f;
        return;
    }

    s_deltaTime = static_cast<float>(now - s_lastFrameSeconds);
    s_totalTime += s_deltaTime;
    s_lastFrameSeconds = now;

    // Clamp huge spikes (e.g. breakpoint debugging) to avoid physics explosions.
    if (s_deltaTime > 0.25f) {
        s_deltaTime = 0.25f;
    }
}

float Time::DeltaTime() { return s_deltaTime; }
float Time::TotalTime() { return s_totalTime; }
float Time::UnscaledDeltaTime() { return s_deltaTime; }
float Time::FixedDeltaTime() { return s_fixedDeltaTime; }

void Time::SetFixedDeltaTime(float seconds) {
    s_fixedDeltaTime = seconds;
}

} // namespace engine
