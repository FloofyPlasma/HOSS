cmake_minimum_required(VERSION 3.30)

add_library(hoss_game SHARED
  Game.cpp
)

target_include_directories(hoss_game
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(hoss_game
  PRIVATE
    hoss::compiler_options
    hoss::engine
)

hoss_enable_tidy(hoss_game)

add_library(hoss::game ALIAS hoss_game)
