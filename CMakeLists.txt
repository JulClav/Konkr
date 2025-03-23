cmake_minimum_required(VERSION 3.7)

project(konkr_cpp CXX)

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

# Add sources files
target_sources(${PROJECT_NAME} PRIVATE konkr.cpp)
target_sources(${PROJECT_NAME} PRIVATE classes/headers/globalInclude.h)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/Game.h)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/Game.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/SdlWrapper.h)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/SdlWrapper.cpp)

target_sources(${PROJECT_NAME} PRIVATE classes/headers/MapLoader.h)
target_sources(${PROJECT_NAME} PRIVATE classes/sources/MapLoader.cpp)

# Configure includes
target_include_directories(${PROJECT_NAME} PRIVATE ${SDL2_INCLUDE_DIRS} ${SDL2_GFX_INCLUDE_DIR})
target_compile_definitions(${PROJECT_NAME} PRIVATE "SDL_MAIN_HANDLED")
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${SDL2_GFX_LIBRARY})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/classes/headers)

IF (MSVC)
	set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
ENDIF()
