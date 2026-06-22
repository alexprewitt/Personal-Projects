# =============================================================================
# LearnEngine — CMake root
# =============================================================================
# Builds the engine static library, sandbox executable, and fetches third-party
# dependencies (SDL2, GLAD, glm, stb, nlohmann/json) via FetchContent.
#
# Minimum CMake 3.20 for reliable FetchContent and target-based linking.
# =============================================================================

cmake_minimum_required(VERSION 3.20)
project(LearnEngine VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Copy runtime assets (shaders, textures) next to the executable after build.
set(LEARNENGINE_ASSETS_SOURCE "${CMAKE_SOURCE_DIR}/assets")
set(LEARNENGINE_ASSETS_DEST   "${CMAKE_BINARY_DIR}/assets")

# --- Third-party dependencies ------------------------------------------------
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)

# SDL2 — windowing, input, OpenGL context
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-2.30.9
    GIT_SHALLOW    TRUE
)
set(SDL_SHARED         OFF CACHE BOOL "" FORCE)
set(SDL_STATIC         ON  CACHE BOOL "" FORCE)
set(SDL_TEST           OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL        OFF CACHE BOOL "" FORCE)

# GLAD — OpenGL function loader (OpenGL 3.3 Core)
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        v0.1.36
    GIT_SHALLOW    TRUE
)

# glm — header-only math
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
    GIT_SHALLOW    TRUE
)

# nlohmann/json — optional scene/config serialization
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(SDL2 glm json)

# GLAD — generate loader library (OpenGL 3.3 Core)
FetchContent_GetProperties(glad)
if(NOT glad_POPULATED)
    FetchContent_Populate(glad)
    add_subdirectory(${glad_SOURCE_DIR}/cmake ${glad_BINARY_DIR}/glad_cmake)
endif()
glad_add_library(glad_gl REPRODUCIBLE LOADER API "gl:core=3.3")

# --- Subprojects -------------------------------------------------------------
add_subdirectory(engine)
add_subdirectory(sandbox)

# --- Post-build: sync assets folder ------------------------------------------
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${LEARNENGINE_ASSETS_SOURCE}"
            "${LEARNENGINE_ASSETS_DEST}"
    COMMENT "Copying assets to build directory"
)

add_dependencies(LearnEngineSandbox copy_assets)
