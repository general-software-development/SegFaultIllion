cmake_minimum_required(VERSION 3.20)
project(OGE LANGUAGES C CXX)

include(CheckRequirements.cmake)

add_library(OGE SHARED
    src/resourceManager.cpp
    src/window.cpp
)

target_include_directories(OGE PUBLIC include)

include(FetchContent)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

target_link_libraries(OGE PUBLIC SDL3::SDL3)
