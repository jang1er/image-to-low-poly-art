# Image to Low Poly Art Converter

Application to convert standard Images to stylized low poly art images.

## Basic Usage

_to be explained_

## Build and Run the Application

### CMAKE Configuration

Run the following commands from the project root directory.
For the debug build:

```bash
cmake --preset debug
```

For the release build:

```bash
cmake --preset release
```

### Building the Application

Run the following commands from the project root directory.
For the debug build:

```bash
cmake --build build --preset debug
```

For the release build:

```bash
cmake --build build --preset release
```

### Running the Application

The executables are located in the `build` directory.
This folder contains the two subdirectories `debug` and `release`, each containing `bin` with the respective executable.

For the debug build, run:

```bash
./build/debug/bin/myProject
```

For the release build, run:

```bash
./build/release/bin/myProject
```

By appending a relative path, like 'assets/images', the application then uses this directory as the base path for image loading.

## Installation

_to be done via CMake_

### Prerequisites

**Zed**

- installed clang compiler or similar which supports C++26
- CMake
- OpenGL 4.6 capable graphics card

**Other Editors**

- have not been tested so far

### Project Dependencies

All dependencies are managed via CMake and will be automatically downloaded and installed.
**List of Dependencies**

- opencv 4.6.0
- GLFW 3.5.1
- GLM 1.0.3
- GLAD 2.0.8
- delaunator 0.4.0
- spdlog 1.17.0
- ImGui 1.92.9b
- ImGui_FD main

## Project Structure

```
.
├── assets                      # assets for the application
│   ├── images
│   └── shaders
├── build                       # build artifacts
├── CMakeLists.txt              # main CMake configuration
├── CMakePresets.json           # CMake presets for building
├── include                     # header files
│   ├── Application
│   ├── Image
│   ├── ProcessingSteps
│   ├── Rendering
│   ├── UI
│   └── Utils                   # utility functions
├── LICENSE
├── README.md
├── src                         # source code
│   ├── Application             # application logic
│   ├── CMakeLists.txt
│   ├── Image                   # image processing logic
│   ├── main.cpp                # main entry point
│   ├── ProcessingSteps         # processing steps to generate low poly art
│   ├── Rendering               # OpenGL specific code
│   └── UI                      # user interface logic using Dear ImGui
└── vendor
```

This tree graph shows the basic structure of the project.
The code is organized into the header files, contained in the `include` directory, and the source code is in the `src` directory.
In these directories, the code is organized into subdirectories based on the functionality it provides.

The root `CMakeLists.txt` file is the main CMake configuration file for the project. It contains the project name, version, and dependencies, as well as the build configuration. All further CMake configuration is done in the subdirectories.
The root `CMakePresets.json` file contains the CMake presets for building the project.

### Important Folders

- `include`: contains the header files for the project.
  - `Utils`: contains utility functions used by the project for general-purpose tasks. Organized into several files with related namespaces.
- `src`: contains the source code for the project.
  - `Image`: contains classes for image loading and handling using opencv.
  - `ProcessingSteps`: defines pipeline steps to process the initial image into low poly art. Each step is a seperate class fullfilling a specific task.
  - `Rendering`: contains OpenGL specific code to provide RAII wrappers for OpenGL objects.
  - `UI`: contains user interface logic using Dear ImGui to provide a graphical user interface, which can change the parameters of the low poly art rendering.
- `vendor`: contains third-party libraries used by the project.
- `build`: contains the build output and debug / release executables.
- `assets/shaders`: contains the shader files for the project.

## Roadmap

### 0.9

- [ ] unit tests using catch2
- [ ] simple ci/cd
- [ ] embedded shader file resources

### 1.0-

- [ ] Updated Camera
- [ ] svg export
- [ ] Performance optimizations
- [ ] performance benchmarks / profiling
- [ ] optimal kmeans cluster count computation
- [ ] ImGui Docking API
