add_library(hoss_compiler_options INTERFACE)

target_compile_options(hoss_compiler_options INTERFACE
  $<$<CXX_COMPILER_ID:MSVC>:
    /W4
    /permissive-
  >

  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:
    -Wall
    -Wextra
  >
)

target_compile_definitions(hoss_compiler_options INTERFACE
  $<$<CONFIG:Debug>:HOSS_DEBUG HOSS_DEBUG_INFO>
  $<$<CONFIG:Release>:HOSS_RELEASE>
  $<$<CONFIG:RelWithDebInfo>:HOSS_RELEASE HOSS_DEBUG_INFO>

  $<$<PLATFORM_ID:Windows>:HOSS_PLATFORM_WINDOWS>
  $<$<PLATFORM_ID:Linux>:HOSS_PLATFORM_LINUX>
  $<$<PLATFORM_ID:Darwin>:HOSS_PLATFORM_MACOS>

  $<$<PLATFORM_ID:Windows>:NOMINMAX WIN32_LEAN_AND_MEAN>
)

add_library(hoss::compiler_options ALIAS hoss_compiler_options)
