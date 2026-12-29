file(GLOB_RECURSE UNIT_TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

if(NOT UNIT_TEST_SOURCES)
  message(STATUS "No unit test source files found in tests/unit-tests")
  return()
endif()

add_executable(unit-tests ${UNIT_TEST_SOURCES})
target_link_libraries(unit-tests PRIVATE
  Catch2::Catch2WithMain
  glad
  glm::glm
  opencv_core
  opencv_imgproc
  opencv_imgcodecs
)

target_include_directories(unit-tests PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/include/Image
  ${PROJECT_SOURCE_DIR}/include/ProcessingSteps
  ${PROJECT_SOURCE_DIR}/include/Utils
  ${PROJECT_SOURCE_DIR}/include/Rendering
  ${PROJECT_SOURCE_DIR}/include/Application
  ${PROJECT_SOURCE_DIR}/include/UI
  ${PROJECT_BINARY_DIR}
  ${opencv_SOURCE_DIR}/modules/core/include
  ${opencv_SOURCE_DIR}/modules/imgproc/include
  ${opencv_SOURCE_DIR}/modules/imgcodecs/include
  ${opencv_BINARY_DIR}
)

include(Catch)
catch_discover_tests(unit-tests)
