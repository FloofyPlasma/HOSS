CPMUsePackageLock(package-lock.cmake)

CPMAddPackage(
  NAME SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG release-3.4.4
  VERSION 3.4.4
  OPTIONS
    "SDL_SHARED ON"
    "SDL_STATIC OFF"
    "SDL_TEST_LIBRARY OFF"
)

CPMAddPackage(
  NAME bgfx
  GITHUB_REPOSITORY bkaradzic/bgfx.cmake
  GIT_TAG v1.143.9226-530
  OPTIONS
    "BGFX_BUILD_TOOLS ON"
    "BGFX_BUILD_EXAMPLES OFF"
    "BGFX_INSTALL OFF"
)

CPMAddPackage(
  NAME imgui
  GITHUB_REPOSITORY ocornut/imgui
  GIT_TAG v1.92.7-docking
  DOWNLOAD_ONLY YES
)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})

CPMAddPackage(
  NAME Jolt
  GITHUB_REPOSITORY jrouwe/JoltPhysics
  VERSION 5.5.0
  SOURCE_SUBDIR "Build"
)

CPMAddPackage(
  NAME glm
  GITHUB_REPOSITORY g-truc/glm
  GIT_TAG 1.0.3
  OPTIONS
    "GLM_ENABLE_CXX_20 ON"
)

CPMAddPackage(
  NAME spdlog
  GITHUB_REPOSITORY gabime/spdlog
  GIT_TAG v1.17.0
  OPTIONS
    "SPDLOG_USE_STD_FORMAT ON"
    "SPDLOG_ENABLE_PCH ON"
)

CPMAddPackage(
  NAME miniaudio
  GITHUB_REPOSITORY mackron/miniaudio
  GIT_TAG 0.11.25
  DOWNLOAD_ONLY YES
)

CPMAddPackage(
  NAME magic_enum
  GITHUB_REPOSITORY Neargye/magic_enum
  GIT_TAG v0.9.7
)
