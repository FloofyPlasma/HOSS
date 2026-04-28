option(HOSS_CLANG_TIDY "Enable clang-tidy analysis" OFF)

if(HOSS_CLANG_TIDY)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy)

  if(NOT CLANG_TIDY_EXE)
    message(WARNING "clang-tidy requested but not found")
    function(hoss_enable_tidy target)
    endfunction()
  else()
    message(STATUS "clang-tidy enabled: ${CLANG_TIDY_EXE}")
    set(HOSS_TIDY_OPTIONS
      ${CLANG_TIDY_EXE}
      --config-file=${CMAKE_SOURCE_DIR}/.clang-tidy
      --warnings-as-errors=*
    )
    function(hoss_enable_tidy target)
      set_target_properties(${target} PROPERTIES
        CXX_CLANG_TIDY "${HOSS_TIDY_OPTIONS}"
      )
    endfunction()
  endif()
else()
  function(hoss_enable_tidy target)
  endfunction()
endif()
