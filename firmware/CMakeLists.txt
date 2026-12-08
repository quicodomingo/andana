# andana firmware: desktop simulator build.
# The UI in src/ is shared with the device build (ESP-IDF, added in Phase 2).
# Build:  cmake -B build && cmake --build build -j   Run: ./build/andana-sim
cmake_minimum_required(VERSION 3.16)
project(andana_sim C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# LVGL, pinned. The device build must use the same version.
set(LV_BUILD_CONF_PATH ${CMAKE_CURRENT_SOURCE_DIR}/sim/lv_conf.h CACHE PATH "" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_THORVG OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_SDL ON CACHE BOOL "" FORCE)
FetchContent_Declare(lvgl GIT_REPOSITORY https://github.com/lvgl/lvgl.git GIT_TAG v9.6.0 GIT_SHALLOW TRUE)

# cJSON: the same JSON parser ESP-IDF ships, so data code is shared as is. Only its two files are used.
FetchContent_Declare(cjson GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git GIT_TAG v1.7.19 GIT_SHALLOW TRUE
                     SOURCE_SUBDIR not-a-folder)

FetchContent_MakeAvailable(lvgl cjson)

find_package(SDL2 REQUIRED)
find_package(CURL REQUIRED)
find_package(Threads REQUIRED)

target_include_directories(lvgl PUBLIC ${SDL2_INCLUDE_DIRS})
target_link_libraries(lvgl PUBLIC ${SDL2_LIBRARIES})

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.c)
add_executable(andana-sim ${APP_SOURCES} ${cjson_SOURCE_DIR}/cJSON.c sim/main.cpp sim/platform_sim.cpp)
target_include_directories(andana-sim PRIVATE src ${cjson_SOURCE_DIR})
target_compile_definitions(andana-sim PRIVATE ANDANA_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(andana-sim PRIVATE lvgl CURL::libcurl Threads::Threads)
