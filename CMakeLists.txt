cmake_minimum_required(VERSION 3.18)
project(DeckFlow2D VERSION 1.0.0 LANGUAGES C)

# ============================================
# OPTIONS
# ============================================
option(BUILD_EDITOR "Build the editor" ON)
option(BUILD_DEMOS "Build demo projects" ON)
option(BUILD_SHARED "Build as shared library" OFF)

# ============================================
# COMPILER
# ============================================
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -pedantic -Wno-unused-parameter)
endif()

# ============================================
# ENGINE CORE
# ============================================
set(ENGINE_CORE
    engine/core/defs.h
    engine/core/types.h
    engine/core/main.h
)

# ============================================
# ENGINE SYSTEMS
# ============================================
set(ENGINE_SCENE
    engine/scene/node.h
)

set(ENGINE_RENDERER
    engine/renderer/renderer.h
)

set(ENGINE_PHYSICS
    engine/physics/physics.h
)

set(ENGINE_AUDIO
    engine/audio/audio.h
)

set(ENGINE_INPUT
    engine/input/input.h
)

set(ENGINE_UI
    engine/ui/ui.h
)

# ============================================
// ALL ENGINE HEADERS
# ============================================
set(ENGINE_HEADERS
    ${ENGINE_CORE}
    ${ENGINE_SCENE}
    ${ENGINE_RENDERER}
    ${ENGINE_PHYSICS}
    ${ENGINE_AUDIO}
    ${ENGINE_INPUT}
    ${ENGINE_UI}
)

# ============================================
// STATIC LIBRARY
# ============================================
add_library(deckflow2d STATIC
    ${ENGINE_HEADERS}
)

target_include_directories(deckflow2d PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(deckflow2d PRIVATE
    DECKFLOW2D_ENABLED
)

# ============================================
// PLATFORM SPECIFIC
# ============================================
if(ANDROID)
    message(STATUS "Building for Android")
    add_subdirectory(engine/platform/android)
endif()

# ============================================
// EDITOR
# ============================================
if(BUILD_EDITOR)
    message(STATUS "Building editor")
    add_subdirectory(editor)
endif()

# ============================================
// DEMOS
# ============================================
if(BUILD_DEMOS)
    message(STATUS "Building demos")
    add_subdirectory(demos/space_shooter)
endif()

# ============================================
// INSTALL
# ============================================
install(TARGETS deckflow2d
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY engine/
    DESTINATION include/deckflow2d
    FILES_MATCHING PATTERN "*.h"
)

# ============================================
// EXPORTS
# ============================================
export(TARGETS deckflow2d FILE deckflow2d-targets.cmake)
export(PACKAGE DeckFlow2D)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/DeckFlow2DConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/DeckFlow2DConfig.cmake
    @ONLY
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/DeckFlow2DConfig.cmake
    DESTINATION lib/cmake/DeckFlow2D
)
