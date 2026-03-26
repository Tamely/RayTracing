cmake_minimum_required(VERSION 3.16)
project(RayTracing)

set(CMAKE_CXX_STANDARD 20)

# ── Fetch GLFW ────────────────────────────────────────────────────────────────
include(FetchContent)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
)

set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

# ── Fetch GLM ─────────────────────────────────────────────────────────────────
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
)

set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(glfw glm)  # both in one call

# ── OpenGL ────────────────────────────────────────────────────────────────────
find_package(OpenGL REQUIRED)

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(RayTracing
        src/main.cpp
        src/Engine/Application.cpp
        src/Engine/Image.cpp
        src/Engine/Random.cpp
        src/Engine/Random.h
        src/Engine/Input/KeyCodes.h
        src/Engine/Input/Input.h
        src/Engine/Input/Input.cpp

        src/ImGui/imgui.cpp
        src/ImGui/imgui_demo.cpp
        src/ImGui/imgui_draw.cpp
        src/ImGui/imgui_tables.cpp
        src/ImGui/imgui_widgets.cpp

        src/ImGui/backends/imgui_impl_opengl3.cpp
        src/ImGui/backends/imgui_impl_glfw.cpp
        src/stb/stb_image.h
        src/ImGui/backends/imgui_impl_glfw.h
        src/RayTracer/Renderer.cpp
        src/RayTracer/Renderer.h
)

target_link_libraries(RayTracing PRIVATE
        glfw
        OpenGL::GL
        glm::glm          # header-only, just wires up the include path
)

target_include_directories(RayTracing PRIVATE
        "${PROJECT_SOURCE_DIR}"
        "${PROJECT_SOURCE_DIR}/src"
        "${PROJECT_SOURCE_DIR}/src/ImGui"
)

# ── Platform-specific tweaks ──────────────────────────────────────────────────
if(APPLE)
    target_link_libraries(RayTracing PRIVATE
            "-framework OpenGL"
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
    )
    target_compile_definitions(RayTracing PRIVATE GL_SILENCE_DEPRECATION)
elseif(WIN32)
    set_target_properties(RayTracing PROPERTIES
            WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()