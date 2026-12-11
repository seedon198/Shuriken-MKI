cmake_minimum_required(VERSION 3.20)
project(shuriken_sim C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# --- SDL2 (via pkg-config; works for SDL2 and sdl2-compat) ------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
# LVGL includes <SDL2/SDL.h>, so the include path must contain the PARENT of the SDL2 dir too.
set(SDL2_ALL_INCLUDE_DIRS "")
foreach(d ${SDL2_INCLUDE_DIRS})
    list(APPEND SDL2_ALL_INCLUDE_DIRS ${d})
    get_filename_component(_parent ${d} DIRECTORY)
    list(APPEND SDL2_ALL_INCLUDE_DIRS ${_parent})
endforeach()

# --- LVGL 9 (fetched, pinned) ----------------------------------------------
include(FetchContent)
set(LV_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "" FORCE)
FetchContent_Declare(
    lvgl
    GIT_REPOSITORY https://github.com/lvgl/lvgl.git
    GIT_TAG        v9.2.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(lvgl)

# LVGL globs src/*.S unconditionally; the only one is the ARM Helium (Cortex-M) blend kernel,
# whose body is #if'd out off-target but whose C-style includes break the macOS arm64 assembler.
# Drop assembly sources from the desktop build (the MVE path is unused here anyway).
get_target_property(_lvgl_srcs lvgl SOURCES)
list(FILTER _lvgl_srcs EXCLUDE REGEX "\\.S$")
set_target_properties(lvgl PROPERTIES SOURCES "${_lvgl_srcs}")

# LVGL's own SDL driver sources need the SDL headers on their include path.
target_include_directories(lvgl PUBLIC ${SDL2_ALL_INCLUDE_DIRS})

# --- firmware (portable app + sim board) ------------------------------------
set(FW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/..")

file(GLOB APP_SOURCES CONFIGURE_DEPENDS ${FW_DIR}/app/src/*.c)

add_executable(shuriken_sim
    main.c
    ${APP_SOURCES}
    ${FW_DIR}/board/sim/board_sim.c
)

target_include_directories(shuriken_sim PRIVATE
    ${FW_DIR}/app/include
    ${FW_DIR}/board
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${SDL2_ALL_INCLUDE_DIRS}
)

target_link_libraries(shuriken_sim PRIVATE lvgl ${SDL2_LIBRARIES})
target_link_directories(shuriken_sim PRIVATE ${SDL2_LIBRARY_DIRS})
