# Engine static library — all reusable engine code lives here.

add_library(LearnEngine STATIC
    src/Core/Application.cpp
    src/Core/EngineContext.cpp
    src/Core/Time.cpp
    src/Core/Log.cpp
    src/Input/InputManager.cpp
    src/Render/Renderer.cpp
    src/Render/Shader.cpp
    src/Render/Mesh.cpp
    src/Render/Camera.cpp
    src/Render/Texture.cpp
    src/Scene/Entity.cpp
    src/Scene/Scene.cpp
    src/Assets/ResourceManager.cpp
)

target_include_directories(LearnEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/external/stb
)

target_link_libraries(LearnEngine
    PUBLIC
        SDL2::SDL2-static
        glad_gl
        glm::glm
        nlohmann_json::nlohmann_json
)

# OpenGL platform library (Windows)
if(WIN32)
    target_link_libraries(LearnEngine PUBLIC opengl32)
elseif(UNIX AND NOT APPLE)
    target_link_libraries(LearnEngine PUBLIC GL)
elseif(APPLE)
    target_link_libraries(LearnEngine PUBLIC "-framework OpenGL")
endif()

target_compile_definitions(LearnEngine
    PUBLIC
        LEARNENGINE_ASSETS_DIR="${LEARNENGINE_ASSETS_DEST}"
)
