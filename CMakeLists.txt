cmake_minimum_required(VERSION 3.13)

list(APPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_SOURCE_DIR})

project(tt-doom LANGUAGES C)

option(TT_BENCHMARK "Run benchmark" OFF)
option(TT_EBREAK_QUIT "Call ebreak on quit" OFF)
option(TT_ASAN "Enable address sanitizer" OFF)
option(TT_ENABLE_SOUND "Enable sound" ON)
option(TT_ENABLE_DEBUG "Enable debug" OFF)

set(TT_BENCHMARK_DEMO "demo1" CACHE STRING "Benchmark demo")
set(TT_IMP_FREQUENCY 65 CACHE STRING "Imp SoC CPU frequency in MHz")
set(TT_ASTEROIDS_FREQUENCY 64 CACHE STRING "Asteroids SoC CPU frequency in MHz")

find_package(doom1wad CONFIG REQUIRED)
find_package(riscv-compiler CONFIG)
find_package(riscv-picolibc CONFIG)
find_package(X11)

set(DOOM_SOURCES 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/dummy.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/am_map.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/doomdef.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/doomstat.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/dstrings.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_event.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_items.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_iwad.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_loop.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_mode.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/d_net.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/f_finale.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/f_wipe.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/g_game.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hu_lib.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hu_stuff.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/info.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/i_cdmus.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/i_endoom.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/i_joystick.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/i_system.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/memio.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_argv.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_bbox.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_cheat.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_config.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_controls.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_fixed.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_menu.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_misc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/m_random.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_ceilng.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_doors.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_enemy.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_floor.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_inter.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_lights.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_map.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_maputl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_mobj.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_plats.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_pspr.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_saveg.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_setup.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_sight.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_spec.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_switch.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_telept.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_tick.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/p_user.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_bsp.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_draw.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_plane.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_segs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_sky.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/r_things.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sha1.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/sounds.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/statdump.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/st_lib.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/st_stuff.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/s_sound.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tables.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/v_video.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wi_stuff.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/w_checksum.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/w_file.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/w_main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/w_wad.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/z_zone.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/w_file_stdc.c
    ${CMAKE_CURRENT_BINARY_DIR}/doom1_wad.c
)

add_library(doom-base INTERFACE)
target_sources(doom-base INTERFACE
    ${DOOM_SOURCES}
)
target_include_directories(doom-base INTERFACE ${CMAKE_CURRENT_BINARY_DIR})

add_executable(file-to-c tools/file_to_c.c)
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(file-to-c PRIVATE -Wall -W -Wextra -Wpedantic)
endif()

add_executable(encode-font tools/encode_font.c)
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(encode-font PRIVATE -Wall -W -Wextra -Wpedantic)
endif()
target_include_directories(encode-font PRIVATE tools)

add_executable(create-imp-tables tools/create_imp_tables.c)
target_compile_definitions(create-imp-tables PRIVATE TT_FREQUENCY=${TT_IMP_FREQUENCY})
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(create-imp-tables PRIVATE -Wall -W -Wextra -Wpedantic)
    target_link_libraries(create-imp-tables PRIVATE m)
endif()

add_executable(create-asteroids-tables tools/create_asteroids_tables.c)
target_compile_definitions(create-asteroids-tables PRIVATE TT_FREQUENCY=${TT_ASTEROIDS_FREQUENCY})
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(create-asteroids-tables PRIVATE -Wall -W -Wextra -Wpedantic)
    target_link_libraries(create-asteroids-tables PRIVATE m)
endif()

add_executable(create-fixedmul-table tools/create_fixedmul_table.c)
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(create-fixedmul-table PRIVATE -Wall -W -Wextra -Wpedantic)
endif()

add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/doom1_wad.c
    COMMAND $<TARGET_FILE:file-to-c> ${DOOM1_WAD} ${CMAKE_CURRENT_BINARY_DIR}/doom1_wad.c ${CMAKE_CURRENT_BINARY_DIR}/doom1_wad.h doom1_wad
    DEPENDS ${DOOM1WAD} $<TARGET_FILE:file-to-c>
)

if(X11_FOUND)
    add_executable(tt-doom-xlib
        src/x11/tt_doom_xlib.c
        src/x11/i_sound.c
        src/x11/i_timer.c
        src/x11/i_video.c
    )
    target_compile_definitions(tt-doom-xlib PRIVATE NORMALUNIX LINUX _DEFAULT_SOURCE SCREENWIDTH=256 SCREENHEIGHT=192)
    target_include_directories(tt-doom-xlib PRIVATE src/x11 src)
    if(TT_ENABLE_ASAN)
        target_compile_options(tt-doom-xlib PRIVATE -fsanitize=address)
        target_link_libraries(tt-doom-xlib PRIVATE asan)
    endif()
    target_link_libraries(tt-doom-xlib PRIVATE doom-base X11::X11)
endif()

if(riscv-compiler_FOUND AND riscv-picolibc_FOUND)
    set(TT_EXTRA_ARGS "")
    if (TT_BENCHMARK)
        set(TT_EXTRA_ARGS ${TT_EXTRA_ARGS} -DTT_BENCHMARK "-DTT_BENCHMARK_DEMO=\\\"${TT_BENCHMARK_DEMO}\\\"")
    endif()
    if (TT_EBREAK_QUIT)
        set(TT_EXTRA_ARGS ${TT_EXTRA_ARGS} -DTT_EBREAK_QUIT)
    endif()
    if(TT_ENABLE_SOUND)
        set(TT_EXTRA_ARGS ${TT_EXTRA_ARGS} -DTT_ENABLE_SOUND)
    endif()
    if(TT_ENABLE_DEBUG)
        set(TT_EXTRA_ARGS ${TT_EXTRA_ARGS} -DTT_ENABLE_DEBUG)
    endif()

    set(DOOM_SOURCES_IMP ${DOOM_SOURCES}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/tt_doom_imp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/init.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/mulsi3.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/fixedmul.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/debug.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/i_input.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/i_sound.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/i_timer.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/i_video.c
        ${CMAKE_CURRENT_BINARY_DIR}/imp_font.c
        ${CMAKE_CURRENT_BINARY_DIR}/imp_tables.c
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/imp_font.c
        COMMAND $<TARGET_FILE:encode-font> imp ${CMAKE_CURRENT_BINARY_DIR}/imp_font.c ${CMAKE_CURRENT_BINARY_DIR}/imp_font.h g_imp_font
        DEPENDS $<TARGET_FILE:encode-font>
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/asteroids_font.c
        COMMAND $<TARGET_FILE:encode-font> asteroids ${CMAKE_CURRENT_BINARY_DIR}/asteroids_font.c ${CMAKE_CURRENT_BINARY_DIR}/asteroids_font.h g_asteroids_font
        DEPENDS $<TARGET_FILE:encode-font>
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/imp_tables.c
        COMMAND $<TARGET_FILE:create-imp-tables> ${CMAKE_CURRENT_BINARY_DIR}/imp_tables.c ${CMAKE_CURRENT_BINARY_DIR}/imp_tables.h
        DEPENDS $<TARGET_FILE:create-imp-tables>
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/imp_fixedmul_table.S
        COMMAND $<TARGET_FILE:create-fixedmul-table> ${CMAKE_CURRENT_BINARY_DIR}/imp_fixedmul_table.S 8
        DEPENDS $<TARGET_FILE:create-fixedmul-table>
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.elf
        COMMAND
            ${RISCV_GCC}
            -march=rv32ezicsr
            -mabi=ilp32e
            -mstrict-align
            -mcmodel=medlow
            -mtune=size
            -mno-relax
            -mno-save-restore
            -Wl,--no-relax
            -fno-builtin
            -O3
            -Wall
            -Wno-format
            -Wno-unused-but-set-variable
            -Wno-unused-const-variable
            -Wno-unused-variable
            -Wno-dangling-pointer
            -o ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.elf
            --specs=${RISCV_PICOLIBC}
            -T${CMAKE_CURRENT_SOURCE_DIR}/src/imp/tt_doom.ld
            -DNDEBUG
            -D_DEFAULT_SOURCE
            -DSCREENWIDTH=128
            -DSCREENHEIGHT=96
            ${TT_EXTRA_ARGS}
            -DTT_IMP
            -DTT_FREQUENCY=${TT_IMP_FREQUENCY}
            -I ${CMAKE_CURRENT_SOURCE_DIR}/src/imp
            -I ${CMAKE_CURRENT_SOURCE_DIR}/src
            -I ${CMAKE_CURRENT_BINARY_DIR}
            ${DOOM_SOURCES_IMP}
        DEPENDS ${DOOM_SOURCES_IMP} ${CMAKE_CURRENT_SOURCE_DIR}/src/imp/tt_doom.ld ${CMAKE_CURRENT_BINARY_DIR}/imp_font.c ${CMAKE_CURRENT_BINARY_DIR}/imp_fixedmul_table.S
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.bin
        COMMAND ${RISCV_OBJCOPY} -O binary ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.elf ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.bin
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.elf
    )

    add_custom_target(tt-doom-imp ALL
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-imp.bin
    )

    set(DOOM_SOURCES_ASTEROIDS ${DOOM_SOURCES}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/tt_doom_asteroids.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/console.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/fixedmul.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_input.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_finish_update.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_sound.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_sound.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_timer.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/i_video.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/init.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/interrupt_handler.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/libc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/memcpy.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/memset.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/mulsi3.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/muldi3.S
        ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/video_interrupt_handler.S
	${CMAKE_CURRENT_BINARY_DIR}/asteroids_font.c
	${CMAKE_CURRENT_BINARY_DIR}/asteroids_tables.c
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/asteroids_tables.c
        COMMAND $<TARGET_FILE:create-asteroids-tables> ${CMAKE_CURRENT_BINARY_DIR}/asteroids_tables.c ${CMAKE_CURRENT_BINARY_DIR}/asteroids_tables.h
        DEPENDS $<TARGET_FILE:create-asteroids-tables>
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.elf
        COMMAND
            ${RISCV_GCC}
            -march=rv32eczicsr_zicond_zcb
            -mabi=ilp32e
            -mno-strict-align
            -mcmodel=medlow
            -mtune=size
            -mno-relax
            -mno-save-restore
            -Wl,--no-relax
            -fno-builtin
            -O3
            -Wall
            -Wno-format
            -Wno-unused-but-set-variable
            -Wno-unused-const-variable
            -Wno-unused-variable
            -Wno-dangling-pointer
            -o ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.elf
            --specs=${RISCV_PICOLIBC}
            -T${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/tt_doom.ld
            -DNDEBUG
            -D_DEFAULT_SOURCE
            -DSCREENWIDTH=256
            -DSCREENHEIGHT=192
            ${TT_EXTRA_ARGS}
            -DTT_ASTEROIDS
            -DTT_FREQUENCY=${TT_ASTEROIDS_FREQUENCY}
            -I ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids
            -I ${CMAKE_CURRENT_SOURCE_DIR}/src
            -I ${CMAKE_CURRENT_BINARY_DIR}
            ${DOOM_SOURCES_ASTEROIDS}
        DEPENDS ${DOOM_SOURCES_ASTEROIDS} ${CMAKE_CURRENT_SOURCE_DIR}/src/asteroids/tt_doom.ld ${CMAKE_CURRENT_BINARY_DIR}/asteroids_font.c
    )

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.bin
        COMMAND ${RISCV_OBJCOPY} -O binary ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.elf ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.bin
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.elf
    )

    add_custom_target(tt-doom-asteroids ALL
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/tt-doom-asteroids.bin
    )
endif()
