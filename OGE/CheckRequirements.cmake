include(CheckIncludeFileCXX)
include(CheckFunctionExists)

set(REQUIRED_HEADERS
    string
    string_view
    memory
    expected 
    utility
    cstdint
    cstdlib
    utility
    SDL3/SDL.h
    SDL3/SDL_main.h
)

set(REQUIRED_FUNCTIONS
    malloc
    free
)

include(FetchContent)
FetchContent_GetProperties(SDL3)

set(CMAKE_REQUIRED_INCLUDES "${sdl3_SOURCE_DIR}/include")

message("--- Checking dependencies for OGE ---")
foreach(HEADER IN LISTS REQUIRED_HEADERS)
    string(MAKE_C_IDENTIFIER "HAVE_${HEADER}" RESULT)
    string(TOUPPER "${RESULT}" RESULT)

    check_include_file_cxx("${HEADER}" ${RESULT})

    if(NOT ${RESULT})
        message(FATAL_ERROR "Required header <${HEADER}> not found")
    endif()
endforeach()

foreach(FUNCTION IN LISTS REQUIRED_FUNCTIONS)
    string(TOUPPER "HAVE_${FUNCTION}" RESULT)

    check_function_exists("${FUNCTION}" ${RESULT})

    if(NOT ${RESULT})
        message(FATAL_ERROR "Required function ${FUNCTION} not found")
    endif()
endforeach()

message("--- OGE dependency check finished ---")
