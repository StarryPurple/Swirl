find_package(GTest REQUIRED)

file(GLOB_RECURSE SWIRL_TEST_SOURCES
  "*_test.cpp"
)

foreach(test_src IN LISTS SWIRL_TEST_SOURCES)
  get_filename_component(test_name "${test_src}" NAME_WE)

  add_executable(${test_name} "${test_src}")

  target_link_libraries(${test_name}
    PRIVATE
    swirl
    GTest::gtest_main
  )

  target_compile_definitions(${test_name} PRIVATE SWIRL_ENABLE_TEST)

  add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

