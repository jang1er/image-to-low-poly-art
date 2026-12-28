cmake_minimum_required(VERSION 3.29.3)

project(image-to-vector-art)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

find_package(OpenGL REQUIRED)

set(BUILD_LIST "core;imgproc;imgcodecs" CACHE STRING "OpenCV modules to build"
    FORCE)
set(BUILD_opencv_apps OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(BUILD_PERF_TESTS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_opencv_python3 OFF CACHE BOOL "" FORCE)
set(CMAKE_SUPPRESS_DEVELOPER_WARNINGS ON CACHE BOOL "" FORCE)
set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)

set(_project_cxx_flags "${CMAKE_CXX_FLAGS}")
set(_project_c_flags "${CMAKE_C_FLAGS}")

# Suppress all warnings for OpenCV only
if(MSVC)
  string(APPEND CMAKE_C_FLAGS   " /w")
  string(APPEND CMAKE_CXX_FLAGS " /w")
else()
  string(APPEND CMAKE_C_FLAGS   " -w")
  string(APPEND CMAKE_CXX_FLAGS " -w")
endif()

FetchContent_Declare(
  opencv
  GIT_REPOSITORY https://github.com/opencv/opencv.git
  GIT_TAG 4.6.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(opencv)

set(CMAKE_CXX_FLAGS "${_project_cxx_flags}")
set(CMAKE_C_FLAGS "${_project_c_flags}")
unset(_project_cxx_flags)
unset(_project_c_flags)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG   3.5.1
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG 1.0.3
)
FetchContent_MakeAvailable(glm)


FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/Dav1dde/glad
  GIT_TAG        v2.0.8
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(glad)
add_subdirectory("${glad_SOURCE_DIR}/cmake" glad_cmake)

glad_add_library(glad
  REPRODUCIBLE
  EXCLUDE_FROM_ALL
  LOADER
  API gl:core=4.6
  EXTENSIONS
    GL_EXT_texture_compression_s3tc
    GL_EXT_texture_compression_rgtc
    GL_ARB_texture_compression_bptc
)

FetchContent_Declare(
  delaunator
  GIT_REPOSITORY https://github.com/delfrrr/delaunator-cpp.git
  GIT_TAG        v0.4.0
)
FetchContent_Populate(delaunator)

add_library(delaunator INTERFACE)
target_include_directories(
delaunator INTERFACE ${delaunator_SOURCE_DIR}/include
)


FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG        v1.17.0
)
FetchContent_MakeAvailable(spdlog)

FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        v1.92.9b
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)

target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_LOADER_GLAD2)
target_link_libraries(imgui PUBLIC glfw glad)

FetchContent_Declare(
  imgui_fd
  GIT_REPOSITORY https://github.com/Julianiolo/ImGuiFD.git
  GIT_TAG main
)
FetchContent_Populate(imgui_fd)

add_library(imgui_fd STATIC
  ${imgui_fd_SOURCE_DIR}/ImGuiFD.cpp
  ${imgui_fd_SOURCE_DIR}/ImGuiFDNative.cpp
)

target_include_directories(imgui_fd PUBLIC
  ${imgui_fd_SOURCE_DIR}
)

target_link_libraries(imgui_fd PUBLIC imgui)

include(CTest)

if(BUILD_TESTING)
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.8.1
  )

  FetchContent_MakeAvailable(Catch2)
  add_subdirectory(tests/unit-tests)
endif()
add_subdirectory(vendor/stb)

# enable warnings again
set(CMAKE_SUPPRESS_DEVELOPER_WARNINGS OFF CACHE BOOL "" FORCE)
set(CMAKE_WARN_DEPRECATED ON CACHE BOOL "" FORCE)

add_subdirectory(src)
