#!/bin/bash
# Compila e roda as suites do PS2Recomp (runtime e IOP) numa pasta de build separada. Uso (Git Bash):
#   tools/testes_runtime.sh            tudo; os logs ficam em %LOCALAPPDATA%\rumble-testes-build\logs
# Falhas conhecidas da ps2x_tests: ver docs/PROXIMO_SOM.md.
RAIZ=$(cd "$(dirname "$0")/.." && pwd -W)
B=$(cygpath -m "${RUMBLE_TESTES_BUILD:-$LOCALAPPDATA/rumble-testes-build}")
P=$RAIZ/PS2Recomp
if [ ! -f "$B/build.ninja" ]; then
    cache() { grep "^$1:" "$P/build/CMakeCache.txt" | cut -d= -f2-; }
    deps=()
    for d in elfio fmt libdwarf nlohmann_json rabbitizer raylib toml11; do
        deps+=("-DFETCHCONTENT_SOURCE_DIR_$(echo $d | tr a-z A-Z)=$P/build/_deps/$d-src")
    done
    cmake -S "$P" -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM="$(cache CMAKE_MAKE_PROGRAM)" \
        -DCMAKE_C_COMPILER="$(cache CMAKE_C_COMPILER)" -DCMAKE_CXX_COMPILER="$(cache CMAKE_CXX_COMPILER)" \
        -DCMAKE_EXE_LINKER_FLAGS="$(cache CMAKE_EXE_LINKER_FLAGS)" \
        -DPS2X_BUILD_TEST=ON -DPS2X_BUILD_STUDIO=OFF -DPS2X_IOP_BUILD_TESTS=ON "${deps[@]}" > /dev/null || exit 1
fi
IOP="ps2_iop_emulator_tests ps2_iop_import_tests ps2_iop_compatibility_tests ps2_iop_import_version_tests ps2_iop_spu2_tests"
CACHE="ps2_gs_clut_cache_tests ps2_gs_memory_cache_tests ps2_gs_texture_cache_tests"
cmake --build "$B" -j 10 --target ps2x_tests $IOP $CACHE | grep -E "error|FAILED"
[ "${PIPESTATUS[0]}" = 0 ] || exit 1
mkdir -p "$B/logs"
cd "$B" || exit 1
for t in $IOP; do ("ps2xIOP/$t.exe" > "logs/$t.log" 2>&1; echo "$t: saida $?") & done
(ctest --test-dir ps2xTest/gs_cache -j 4 --output-on-failure > logs/gs_cache.log 2>&1; echo "gs_cache (ctest): saida $?, $(grep "tests passed" logs/gs_cache.log)") &
(ps2xTest/ps2x_tests.exe > logs/ps2x_tests.log 2>&1; echo "ps2x_tests: saida $?") &
wait
grep -aE "FAIL|Failed|Passed|passed|Total" logs/ps2x_tests.log | tail -40
