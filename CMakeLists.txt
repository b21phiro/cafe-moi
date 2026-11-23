cmake_minimum_required(VERSION 3.28)
project(CafeMoi LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(${PROJECT_NAME} src/main.cpp
        src/Cafemoi.cpp
        src/Menu.cpp
        src/AssetsManager.cpp
        src/InputManager.cpp
        src/Play.cpp
        src/components/TagComponent.cpp
        src/components/SpriteComponent.cpp
        src/EntityManager.cpp
        src/ComponentManager.cpp
        src/World.cpp
        src/Camera.cpp
        src/GameSettings.cpp
        src/components/SpeedComponent.cpp
        src/systems/MoveSystem.cpp
        src/components/AnimatedSpriteComponent.cpp
        src/systems/RenderSystem.cpp
        src/Animation.cpp
        src/graphics/Material.cpp
        src/building/Tile.cpp
        src/building/Floor.cpp
        src/building/Building.cpp
        src/building/Wall.cpp
        src/building/Wall.h
        src/systems/SpawnSystem.cpp
        src/systems/SpawnSystem.h
        src/building/Border.cpp
        src/building/Border.h
        src/components/PositionComponent.cpp
        src/components/PositionComponent.h
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SFML::Graphics
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)

# Resources

file(GLOB_RECURSE RESOURCE_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/*"
)

add_custom_target(update_resources
        COMMAND ${CMAKE_COMMAND} -E remove_directory
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
        DEPENDS ${RESOURCE_FILES}
        COMMENT "Updating resources..."
)

add_dependencies(${PROJECT_NAME} update_resources)

# CafeMoi-tests

Include(FetchContent)
FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.8.1 # or a later release
)
FetchContent_MakeAvailable(Catch2)

add_executable(${PROJECT_NAME}-tests
        tests/test_main.cpp
)

target_link_libraries(${PROJECT_NAME}-tests PRIVATE
        Catch2::Catch2WithMain
        SFML::Graphics)