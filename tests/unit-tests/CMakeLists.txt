file(GLOB_RECURSE UNIT_TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

if(NOT UNIT_TEST_SOURCES)
  message(STATUS "No unit test source files found in tests/unit-tests")
  return()
endif()

add_executable(unit-tests ${UNIT_TEST_SOURCES})
target_link_libraries(unit-tests PRIVATE Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(unit-tests)
