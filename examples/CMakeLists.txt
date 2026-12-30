cmake_minimum_required(VERSION 3.11)
project(glgame2d_examples)

set(GAME_SOURCES "src/game.cpp")
set(FONT_SOURCES "src/font.cpp")

# Only include the icon resource if we are on Windows
if(WIN32)
    list(APPEND GAME_SOURCES "resources.rc")
    list(APPEND FONT_SOURCES "resources.rc")
endif()

add_executable(minimal "src/minimal.cpp")
target_link_libraries(minimal PRIVATE glgame2d)

add_executable(game ${GAME_SOURCES})
target_link_libraries(game PRIVATE glgame2d)

add_executable(font ${FONT_SOURCES})
target_link_libraries(font PRIVATE glgame2d)

if(EMSCRIPTEN)
    foreach(example minimal game font)
        set_target_properties(${example} PROPERTIES SUFFIX ".html")
        target_link_options(${example} PRIVATE
            "SHELL:--preload-file \"${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets\""
            "SHELL:--shell-file \"${CMAKE_CURRENT_SOURCE_DIR}/shell.html\""
            "-sALLOW_MEMORY_GROWTH=1"
        )
        set_property(TARGET ${example} APPEND PROPERTY
            LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/shell.html"
        )
    endforeach()
endif()
