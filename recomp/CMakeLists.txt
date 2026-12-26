cmake_minimum_required(VERSION 3.20)
project(RumbleRacingRecomp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PS2RECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../PS2Recomp")
set(PS2RECOMP_BUILD "${PS2RECOMP_ROOT}/build")
set(RECOMP_OUT "${CMAKE_CURRENT_SOURCE_DIR}/output")

# FFmpeg (videos .FLM) segue a opcao com que o runtime foi compilado, para os dois lados concordarem.
load_cache("${PS2RECOMP_BUILD}" READ_WITH_PREFIX RUNTIME_ PS2X_ENABLE_FFMPEG)
set(FFMPEG_BIN "${PS2RECOMP_BUILD}/ThirdParty/ffmpeg-prefix/src/ffmpeg_external/bin")

if(EXISTS "${PS2RECOMP_ROOT}/ps2xRuntime/CMakeLists.txt")
    find_program(SCCACHE_PROG sccache)
    if(SCCACHE_PROG)
        set(CMAKE_CXX_COMPILER_LAUNCHER "${SCCACHE_PROG}")
    endif()
endif()

file(GLOB RECOMP_SOURCES CONFIGURE_DEPENDS "${RECOMP_OUT}/*.cpp")

# Microprogramas VU1 recompilados a partir do ELF (saida na pasta de build, fora do git).
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(VU1_GENERATOR "${CMAKE_CURRENT_SOURCE_DIR}/../tools/vu1_recompile.py")
set(GAME_ELF "${CMAKE_CURRENT_SOURCE_DIR}/../disc/SLUS_201.74")
set(VU1_PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/vu1_programs.cpp")
add_custom_command(
    OUTPUT "${VU1_PROGRAMS}"
    COMMAND "${Python3_EXECUTABLE}" "${VU1_GENERATOR}" "${GAME_ELF}" "${VU1_PROGRAMS}"
    DEPENDS "${VU1_GENERATOR}" "${GAME_ELF}"
    VERBATIM
)

add_executable(rumble_recomp
    "${PS2RECOMP_ROOT}/ps2xRuntime/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/rumble_overrides.cpp"
    "${VU1_PROGRAMS}"
    ${RECOMP_SOURCES}
)

# Use unity build for generated files so 2,000+ small TUs compile quickly.
set_target_properties(rumble_recomp PROPERTIES
    UNITY_BUILD ON
    UNITY_BUILD_BATCH_SIZE 32
)

set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/rumble_overrides.cpp" PROPERTIES
    SKIP_UNITY_BUILD_INCLUSION TRUE
)
set_source_files_properties("${VU1_PROGRAMS}" PROPERTIES
    SKIP_UNITY_BUILD_INCLUSION TRUE
    COMPILE_OPTIONS "-O3"
)

# Keep giant pseudo-functions (data/VU microcode past 0x1D7BB8) isolated at -O0 so Clang doesn't stall.
foreach(HUGE_TU
    "${RECOMP_OUT}/register_functions.cpp"
    "${RECOMP_OUT}/sub_001D7BB0_0x1d7bb0.cpp"
    "${RECOMP_OUT}/sub_001E5AB0_0x1e5ab0.cpp"
    "${RECOMP_OUT}/sub_001E6940_0x1e6940.cpp"
    "${RECOMP_OUT}/sub_001E7078_0x1e7078.cpp"
    "${RECOMP_OUT}/sub_001E85A0_0x1e85a0.cpp")
    if(EXISTS "${HUGE_TU}")
        set_source_files_properties("${HUGE_TU}" PROPERTIES
            SKIP_UNITY_BUILD_INCLUSION TRUE
            COMPILE_OPTIONS "-O0"
        )
    endif()
endforeach()

target_include_directories(rumble_recomp PRIVATE
    "${RECOMP_OUT}"
    "${PS2RECOMP_ROOT}/ps2xRuntime/include"
    "${PS2RECOMP_ROOT}/ps2xRuntime/src/lib/Kernel"
    "${PS2RECOMP_ROOT}/ps2xIOP/include"
    "${PS2RECOMP_BUILD}/_deps/raylib-src/src"
)

target_compile_definitions(rumble_recomp PRIVATE
    PS2_RUNTIME_LOGS=0
    PS2X_HAS_FFMPEG=$<BOOL:${RUNTIME_PS2X_ENABLE_FFMPEG}>
    PS2X_DEFAULT_BOOT_ELF="disc/SLUS_201.74"
)

target_compile_options(rumble_recomp PRIVATE
    -msse4.1
    -Wno-unused-label
    -Wno-unused-variable
    -Wno-unused-but-set-variable
    -Wno-parentheses-equality
)

target_link_libraries(rumble_recomp PRIVATE
    "${PS2RECOMP_BUILD}/ps2xRuntime/libps2_runtime.a"
    "${PS2RECOMP_BUILD}/ps2xIOP/libps2_iop.a"
    "${PS2RECOMP_BUILD}/_deps/raylib-build/raylib/libraylib.a"
    winmm
    gdi32
    opengl32
    ws2_32
    ole32
    shell32
    user32
    advapi32
)

if(RUNTIME_PS2X_ENABLE_FFMPEG)
    target_link_libraries(rumble_recomp PRIVATE
        "${FFMPEG_BIN}/avcodec.lib"
        "${FFMPEG_BIN}/avutil.lib"
        "${FFMPEG_BIN}/swscale.lib"
    )
    add_custom_command(TARGET rumble_recomp POST_BUILD
        COMMAND "${CMAKE_COMMAND}" "-Dsource_dir=${FFMPEG_BIN}" "-Ddest_dir=$<TARGET_FILE_DIR:rumble_recomp>"
                -P "${PS2RECOMP_ROOT}/ps2xRuntime/cmake/CopyFfmpegDlls.cmake"
        VERBATIM
    )
endif()

# -mwindows: sem janela de console; aberto pelo Explorer, o log vai para rumble_log.txt.
target_link_options(rumble_recomp PRIVATE -static -mwindows)
