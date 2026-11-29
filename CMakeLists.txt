cmake_minimum_required(VERSION 3.16)

# Compatibilidad con dependencias antiguas (FreeType)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(mini_engine CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SDL3 y SDL3_ttf descargados y compilados automáticamente
include(FetchContent)

FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
)

FetchContent_Declare(SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.0
)

set(SDLTTF_VENDORED ON)

FetchContent_MakeAvailable(SDL3 SDL3_ttf)

# La librería
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(engine STATIC ${ENGINE_SOURCES})

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/engine
)

target_link_libraries(engine PUBLIC
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
)

# Función para crear programas
function(add_game name)
    add_executable(${name} ${ARGN})

    target_link_libraries(${name} PRIVATE engine)

    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:${name}>/assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets/fonts
            $<TARGET_FILE_DIR:${name}>/assets/fonts
    )
endfunction()

add_subdirectory(examples)
