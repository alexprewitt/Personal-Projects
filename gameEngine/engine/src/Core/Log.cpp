// =============================================================================
// File: Log.cpp
// System: Core / Debug
// =============================================================================

#include "engine/Core/Log.h"

#include <iostream>

namespace engine {

LogLevel Log::s_minLevel = LogLevel::Info;

void Log::SetMinLevel(LogLevel level) {
    s_minLevel = level;
}

void Log::Info(std::string_view message) {
    Write(LogLevel::Info, "INFO", message);
}

void Log::Warn(std::string_view message) {
    Write(LogLevel::Warn, "WARN", message);
}

void Log::Error(std::string_view message) {
    Write(LogLevel::Error, "ERROR", message);
}

void Log::Write(LogLevel level, std::string_view tag, std::string_view message) {
    if (static_cast<int>(level) < static_cast<int>(s_minLevel)) {
        return;
    }

    std::ostream& out = (level == LogLevel::Error) ? std::cerr : std::cout;
    out << "[" << tag << "] " << message << '\n';
}

} // namespace engine
