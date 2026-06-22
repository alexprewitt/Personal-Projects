#pragma once

// =============================================================================
// File: Assert.h
// System: Core / Debug
// =============================================================================
// Debug assertion macros used throughout the engine. In Debug builds, failed
// assertions log and break into the debugger. In Release builds they compile out.
//
// When to edit: Add custom assertion helpers or integrate with a crash reporter.
// =============================================================================

#include "engine/Core/Log.h"

#include <cstdlib>
#include <string>

namespace engine {

#if defined(_DEBUG) || !defined(NDEBUG)
    #define LE_ASSERT(condition, message)                                      \
        do {                                                                   \
            if (!(condition)) {                                                \
                engine::Log::Error(                                            \
                    std::string("ASSERT FAILED: ") + #condition + " — " + (message)); \
                std::abort();                                                  \
            }                                                                  \
        } while (0)
#else
    #define LE_ASSERT(condition, message) ((void)0)
#endif

#define LE_ASSERT_ALWAYS(message) LE_ASSERT(false, message)

} // namespace engine
