cmake_minimum_required(VERSION 3.7)

project(konkr_cpp CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find SDL2
find_package(SDL2 REQUIRED)

# Find SDL2_gfx
find_path(SDL2_GFX_INCLUDE_DIR SDL2_gfxPrimitives.h
    HINTS /usr/include /usr/local/include /usr/include/SDL2
)

find_library(SDL2_GFX_LIBRARY NAMES SDL2_gfx
    HINTS /usr/lib /usr/local/lib /usr/lib/x86_64-linux-gnu
)

if (NOT SDL2_GFX_INCLUDE_DIR OR NOT SDL2_GFX_LIBRARY)
    message(FATAL_ERROR "SDL2_gfx not found")
endif()
include_directories(${SDL2_GFX_INCLUDE_DIR})

add_executable(${PROJECT_NAME} "")

# Find SDL2_image
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS})

# Find and config doxygen
option(BUILD_DOC "Doxygen documentation" ON)
if(BUILD_DOC)
    find_package(Doxygen REQUIRED)

    set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
    set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

    configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)

    add_custom_target(doc_doxygen
        COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Documentation with Doxygen"
        VERBATIM)

        message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")
endif()


# Add sources files
target_sources(${PROJECT_NAME} PRIVATE konkr.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/globalInclude.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/headers/FontHershey.hpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/TileFactory.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/TileFactory.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Game.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/Game.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Tile.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/Tile.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Tiles.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/Tiles.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Huds.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/headers/HudHelper.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/HudHelper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/PolyHelper.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/PolyHelper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/TextureHelper.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/TextureHelper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/SdlWrapper.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/SdlWrapper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/PlayerHelper.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/PlayerHelper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/MapLoader.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/MapLoader.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Units.hpp)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/Units.cpp)



# Configure includes
target_include_directories(${PROJECT_NAME} PRIVATE ${SDL2_INCLUDE_DIRS} ${SDL2_GFX_INCLUDE_DIR})
target_compile_definitions(${PROJECT_NAME} PRIVATE "SDL_MAIN_HANDLED")

if(NOT SDL2_IMAGE_LIBRARIES)
    set(SDL2_IMAGE_LIBRARIES SDL2_image)
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_GFX_LIBRARY}
    ${SDL2_IMAGE_LIBRARIES}
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/classes/headers)

IF (MSVC)
	set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
ENDIF()
