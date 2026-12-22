#include "game_overrides.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "ps2_stubs.h"

#include <cstdio>
#include <iostream>

namespace
{
#if !PS2X_HAS_FFMPEG
    // Only for runtimes built without FFmpeg: without a decoder the movie cannot play.
    void stubSkipFmv(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        const char *path = reinterpret_cast<const char *>(rdram + (GPR_U32(ctx, 4) & PS2_RAM_MASK));
        std::fprintf(stderr, "[rumble] override: skip FMV sub_001B9420(\"%s\") (no FFmpeg)\n", path);
        SET_GPR_S32(ctx, 2, 0);
        ctx->pc = GPR_U32(ctx, 31);
    }
#endif

    void applyRumbleRacingOverrides(PS2Runtime &runtime)
    {
        std::cerr << "[rumble] applying game overrides for SLUS_201.74\n";
        // libkernel entries the analyzer missed. The library around them is HLE, so the guest versions
        // would read SREGs and send commands through state that is never set up.
        runtime.registerFunction(0x0010B630u, &ps2_stubs::sceSifGetSreg);
        runtime.registerFunction(0x0010B648u, &ps2_stubs::sceSifSetSreg);
        runtime.registerFunction(0x0010BB50u, &ps2_stubs::sceSifSendCmd); // isceSifSendCmd
#if PS2X_HAS_FFMPEG
        runtime.registerFunction(0x00107450u, &ps2_stubs::sceMpegDelete); // frees the decoder and its frames
#else
        runtime.registerFunction(0x001B9420u, &stubSkipFmv);
#endif
    }
}

PS2_REGISTER_GAME_OVERRIDE(
    "Rumble Racing (USA)",
    "SLUS_201.74",
    0x00100008u,
    0u,
    &applyRumbleRacingOverrides)
