# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.21)
project(botam LANGUAGES C CXX)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(deps "${PROJECT_SOURCE_DIR}/build/deps")
if(NOT EXISTS "${deps}/fonts.c")
    message(FATAL_ERROR "Run python3 tools/fonts.py first")
endif()
if(BT_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined -no-pie)
endif()
add_compile_options(-ffunction-sections -fdata-sections)
add_link_options(-Wl,--gc-sections)
add_library(bt_fonts STATIC core/third_party/hb.cc core/third_party/stb.c "${deps}/fonts.c")
target_include_directories(bt_fonts PUBLIC "${deps}" build)
target_compile_options(bt_fonts PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions;-fno-rtti>)
add_compile_options(-Wall -Wextra -Wpedantic -Werror)
include_directories(core/include core/src)
add_library(botam STATIC "${deps}/strings.c" core/src/core.c core/src/sun.c core/src/apps/home.c
            core/src/apps/brand.c core/src/apps/calls.c
            core/src/apps/messages.c core/src/apps/write.c core/src/apps/money.c
            core/src/apps/bangla.c
            core/src/apps/day.c
            core/src/apps/safety.c
            core/src/apps/flow.c
            core/src/apps/web.c
            core/src/text/arena.c core/src/text/text.c core/src/text/phonetic.c core/src/gfx/gfx.c
            core/src/ui/layout.c core/src/ui/keys.c core/src/ui/theme.c core/src/ui/parts.c)
target_link_libraries(botam PUBLIC bt_fonts m)
add_library(bt_sim STATIC ports/sim/sim.c ports/sim/store.c "${deps}/preview_fonts.c")
target_include_directories(bt_sim PUBLIC ports/sim)
target_link_libraries(bt_sim PUBLIC botam)
enable_testing()
add_executable(text_test tests/core/text.c)
target_link_libraries(text_test PRIVATE botam)
if(EMSCRIPTEN)
    add_executable(phone ports/sim/sim.c)
    target_link_libraries(phone PRIVATE bt_sim)
    target_link_options(phone PRIVATE --no-entry -sMODULARIZE=1 -sEXPORT_NAME=Botam
        -sENVIRONMENT=web -sFILESYSTEM=0 -sABORTING_MALLOC=0
        "-sEXPORTED_FUNCTIONS=_bt_sim_open,_bt_sim_close,_bt_sim_key,_bt_sim_step,_bt_sim_pixels,_bt_sim_title,_bt_sim_brand,_bt_sim_start,_bt_sim_logo,_bt_sim_ring,_bt_sim_scam,_bt_sim_demo,_bt_sim_words,_bt_sim_install,_bt_sim_enable_reader,_bt_sim_read,_bt_sim_language"
        "-sEXPORTED_RUNTIME_METHODS=cwrap,UTF8ToString")
else()
    add_executable(bt_native ports/sim/main.c)
    target_link_libraries(bt_native PRIVATE bt_sim)
    file(COPY ports/sim/botam-sim DESTINATION "${CMAKE_BINARY_DIR}"
         FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE
                          WORLD_READ WORLD_EXECUTE)
    add_executable(sim_test tests/core/sim.c tests/port/bt_port_check.c)
    target_include_directories(sim_test PRIVATE tests/port)
    target_link_libraries(sim_test PRIVATE bt_sim)
    add_test(NAME simulator COMMAND sim_test)
    add_executable(walk tests/core/walk.c)
    target_link_libraries(walk PRIVATE bt_sim)
    add_test(NAME walk COMMAND walk)
    set_tests_properties(simulator PROPERTIES WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME text COMMAND text_test)
    add_executable(fixtures tests/core/fixtures.c)
    target_link_libraries(fixtures PRIVATE botam)
    add_test(NAME fixtures COMMAND python3 "${PROJECT_SOURCE_DIR}/tests/core/fixtures.py"
             $<TARGET_FILE:fixtures>)
    add_executable(parts_test tests/core/parts.c)
    target_link_libraries(parts_test PRIVATE botam)
    add_test(NAME parts COMMAND parts_test)
    add_executable(port_test ports/template/bt_port_template.c tests/port/bt_port_check.c
                   tests/port/main.c)
    add_test(NAME template COMMAND port_test)
endif()
