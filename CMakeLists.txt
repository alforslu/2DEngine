cmake_minimum_required(VERSION 4.0)
# Not tried on lower than 4.3.3

project(2DECS)

# For clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Vendored
include(FetchContent)

FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.22
    EXCLUDE_FROM_ALL
)

FetchContent_Declare(SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.2
    GIT_SUBMODULES ""
    EXCLUDE_FROM_ALL
)

set(SDLTTF_VENDORED OFF)
FetchContent_MakeAvailable(SDL3 SDL3_ttf)

# Create game executable target as usual
add_executable(2DECS src/main.cpp src/registry.cpp src/shapes.cpp src/systems/render.cpp src/systems/update_movement.cpp src/systems/update_controller.cpp src/systems/update_input.cpp src/systems/update_collision.cpp)

target_include_directories(2DECS PRIVATE include)

# Link to the actual SDL3 library.
target_link_libraries(2DECS PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
