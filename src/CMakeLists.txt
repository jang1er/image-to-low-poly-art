add_executable(myProject
    main.cpp
)

set_target_properties(myProject PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_subdirectory(Application)
add_subdirectory(Image)
add_subdirectory(ProcessingSteps)
add_subdirectory(Rendering)
add_subdirectory(UI)

target_include_directories(myProject PRIVATE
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

target_link_libraries(myProject PRIVATE
  delaunator
  spdlog::spdlog
  imgui
  imgui_fd
  opencv_core
  opencv_imgproc
  opencv_imgcodecs
  OpenGL::GL
  glm::glm
  glfw
  glad
)

target_compile_features(myProject PRIVATE cxx_std_20)
