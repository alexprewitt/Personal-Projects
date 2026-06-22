#pragma once

// =============================================================================
// File: Log.h
// System: Core / Debug
// =============================================================================
// Simple leveled logger (Info, Warn, Error). All engine systems should log
// through here instead of std::cout so output is consistent and filterable.
//
// Interacts with: Every subsystem — especially Shader and ResourceManager for
// compile/load failure messages.
//
// When to edit: Add file logging, timestamps, or log categories.
// Future upgrade: hook into an in-engine debug console or ImGui log panel.
// =============================================================================

#include <string>
#include <string_view>

namespace engine {

enum class LogLevel {
    Info,
    Warn,
    Error
};

class Log {
public:
    static void Info(std::string_view message);
    static void Warn(std::string_view message);
    static void Error(std::string_view message);

    static void SetMinLevel(LogLevel level);

private:
    static void Write(LogLevel level, std::string_view tag, std::string_view message);
    static LogLevel s_minLevel;
};

} // namespace engine

#define LE_LOG_INFO(msg)  engine::Log::Info(msg)
#define LE_LOG_WARN(msg)  engine::Log::Warn(msg)
#define LE_LOG_ERROR(msg) engine::Log::Error(msg)
