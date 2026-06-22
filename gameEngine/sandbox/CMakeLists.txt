# Sandbox executable — demonstrates how to consume the engine from game code.

add_executable(LearnEngineSandbox
    src/main.cpp
    src/SandboxApplication.cpp
    src/SandboxScene.cpp
)

target_include_directories(LearnEngineSandbox PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(LearnEngineSandbox PRIVATE LearnEngine)

# Working directory = build dir so relative asset paths resolve.
set_target_properties(LearnEngineSandbox PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
)
