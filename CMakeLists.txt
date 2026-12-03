cmake_minimum_required(VERSION 3.20)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

project(SegFaultillion LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

add_executable(SegFaultillion src/main.cpp)
add_subdirectory(OGE)

target_compile_features(OGE PUBLIC cxx_std_23)

target_link_libraries(SegFaultillion PRIVATE SDL3::SDL3)
target_link_libraries(SegFaultillion PRIVATE OGE)

if(WIN32 AND TARGET SDL3::SDL3-shared)
    add_custom_command(
        TARGET SegFaultillion POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3-shared>
        $<TARGET_FILE_DIR:SegFaultillion>
    )
endif()
