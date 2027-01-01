cmake_minimum_required(VERSION 3.11)
project(glgame2d_tests)

# Obtain Catch2

include(FetchContent)
FetchContent_Declare(
    catch2
    GIT_REPOSITORY    https://github.com/catchorg/Catch2.git
    GIT_TAG           v3.9.1
)
FetchContent_MakeAvailable(catch2)

include(Catch)

# Tests

add_executable(glgame2d_tests
    "tests.cpp"
    "button_state_tests.cpp"
    "camera_tests.cpp"
    "entity_tests.cpp"
    "font_renderer_tests.cpp"
    "font_tests.cpp"
    "gamepad_tests.cpp"
    "logging_tests.cpp"
    "mixer_tests.cpp"
    "shader_tests.cpp"
    "sprite_tests.cpp"
    "texture_tests.cpp"
    "texture_config_tests.cpp"
    "texture_format_tests.cpp"
    "tilemap_tests.cpp"
)

target_link_libraries(glgame2d_tests PRIVATE
    glgame2d
    Catch2::Catch2WithMain
)

catch_discover_tests(glgame2d_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
