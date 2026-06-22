// =============================================================================
// File: main.cpp
// System: Game / Sandbox entry point
// =============================================================================
// Application starts here. Trace: main -> SandboxApplication::Run -> engine loop.
// =============================================================================

#include "sandbox/SandboxApplication.h"

int main() {
    sandbox::SandboxApplication app;
    return app.Run();
}
