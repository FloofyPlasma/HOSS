cmake_minimum_required(VERSION 3.30)

set(MINIAUDIO_DIR ${miniaudio_SOURCE_DIR})

add_library(hoss_engine STATIC
  private/Application.cpp
  private/Keyvalues.cpp
  private/world/EntityPool.cpp
  private/world/EntityFactory.cpp
  private/world/World.cpp
  private/world/MapLoader.cpp

  private/rendering/imgui_impl_bgfx.cpp
)

target_include_directories(hoss_engine
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/public
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/private
    ${MINIAUDIO_DIR}
)


target_link_libraries(hoss_engine
  PUBLIC
    hoss::compiler_options
    # glm::glm
    magic_enum::magic_enum
  PRIVATE
    SDL3::SDL3
    bgfx
    # Jolt
    imgui
    spdlog::spdlog
)

hoss_enable_tidy(hoss_engine)

add_library(hoss::engine ALIAS hoss_engine)
