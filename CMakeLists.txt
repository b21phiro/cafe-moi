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

add_executable(
    ${PROJECT_NAME}
        src/main.cpp
        src/cafemoi.cpp
        src/data_file.cpp
        src/button.cpp
        src/main_menu.cpp
        src/resource_manager.cpp
        src/pointer.cpp
        src/game.cpp
        src/keyboard.cpp
        src/entity_manager.cpp
        src/component_manager.cpp
        src/components/speed.cpp
        src/components/tag.cpp
        src/components/sprite.cpp
        src/systems/render_system.cpp
        src/camera.cpp
        src/components/position.cpp
        src/systems/movement_system.cpp
        src/components/animated_sprite.cpp
        includes/animation.h
        src/animation.cpp
        includes/animation_enum.h
        includes/systems/animation_system.h
        src/systems/animation_system.cpp
)

target_compile_features(${PROJECT_NAME}
    PRIVATE
        cxx_std_17)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SFML::Graphics)

# includes folder
target_include_directories(${PROJECT_NAME}
    PRIVATE
        includes)
target_link_directories(${PROJECT_NAME}
    INTERFACE
        includes)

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

add_executable(${PROJECT_NAME}-tests tests/test_main.cpp
        includes/data_file.h
        src/data_file.cpp
        src/button.cpp
        src/resource_manager.cpp
        includes/pointer.h
        src/pointer.cpp)

target_link_libraries(${PROJECT_NAME}-tests PRIVATE
        Catch2::Catch2WithMain
        SFML::Graphics)