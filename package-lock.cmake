# CPM Package Lock
# This file should be committed to version control

# SDL3
CPMDeclarePackage(SDL3
  NAME SDL3
  VERSION 3.4.4
  GIT_TAG release-3.4.4
  GITHUB_REPOSITORY libsdl-org/SDL
  OPTIONS
    "SDL_SHARED ON"
    "SDL_STATIC OFF"
    "SDL_TEST_LIBRARY OFF"
)
# bgfx
CPMDeclarePackage(bgfx
  NAME bgfx
  GIT_TAG v1.143.9226-530
  GITHUB_REPOSITORY bkaradzic/bgfx.cmake
  OPTIONS
    "BGFX_BUILD_TOOLS OFF"
    "BGFX_BUILD_EXAMPLES OFF"
    "BGFX_INSTALL OFF"
)
# imgui
CPMDeclarePackage(imgui
  NAME imgui
  GIT_TAG v1.92.7-docking
  DOWNLOAD_ONLY YES
  GITHUB_REPOSITORY ocornut/imgui
)
# Jolt
CPMDeclarePackage(Jolt
  NAME Jolt
  VERSION 5.5.0
  GITHUB_REPOSITORY jrouwe/JoltPhysics
  SOURCE_SUBDIR Build
)
# glm
CPMDeclarePackage(glm
  NAME glm
  GIT_TAG 1.0.3
  GITHUB_REPOSITORY g-truc/glm
  OPTIONS
    "GLM_ENABLE_CXX_20 ON"
)
# spdlog
CPMDeclarePackage(spdlog
  NAME spdlog
  GIT_TAG v1.17.0
  GITHUB_REPOSITORY gabime/spdlog
  OPTIONS
    "SPDLOG_USE_STD_FORMAT ON"
    "SPDLOG_ENABLE_PCH ON"
)
# miniaudio
CPMDeclarePackage(miniaudio
  NAME miniaudio
  GIT_TAG 0.11.25
  DOWNLOAD_ONLY YES
  GITHUB_REPOSITORY mackron/miniaudio
)
