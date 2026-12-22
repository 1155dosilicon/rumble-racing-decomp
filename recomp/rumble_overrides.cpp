#include "game_overrides.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"

#include <cstdio>
#include <iostream>

namespace
{
#if !PS2X_HAS_FFMPEG
    // Temporary override until FFmpeg + AUDIO.IRX SIF bridge are enabled:
    // Opening an .FLM stream parses VAGM audio chunks that bump parent CD buffer refcounts
    // in gp[-0x1B48]. With AUDIO.IRX bypassed, those chunks are never freed, so sub_00125E30(1)
    // refuses to pop back to FE2.TRK;1 (idx=0) and the loading screen stalls forever at 0%.
    void stubSkipFmv(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)runtime;
        const char *path = reinterpret_cast<const char *>(rdram + (GPR_U32(ctx, 4) & PS2_RAM_MASK));
        std::fprintf(stderr, "[rumble] override: skip FMV sub_001B9420(\"%s\") (no FFmpeg/AUDIO)\n", path);
        SET_GPR_S32(ctx, 2, 0);
        ctx->pc = GPR_U32(ctx, 31);
    }
#endif

    // Temporary Stage 3/4 bring-up overrides:
    // AUDIO.IRX SIF command forwarding (EE->IOP sceSifSendCmd + IOP->EE reply callback)
    // is not yet implemented in ps2xRuntime/ps2xIOP. Without replies, sub_001B6100 spins
    // on sceSifGetSreg(0x1F), and sub_001AB860 spins on gp+0x1AEC (set by callback sub_001ABD80).
    // Remove once bidirectional EE<->IOP SIF command forwarding is implemented.
    void stubAudioSifInit(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        std::cerr << "[rumble] override: sub_001B6100 (AUDIO.IRX SIF init) -> -1 (temporary bypass)\n";
        SET_GPR_S32(ctx, 2, -1);
        ctx->pc = GPR_U32(ctx, 31);
    }

    void stubAudioSifWait(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        // Clear pending flag (gp+0x1AE8) and mark reply ready (gp+0x1AEC=1), return 1.
        SET_GPR_S32(ctx, 2, 1);
        ctx->pc = GPR_U32(ctx, 31);
    }

    void stubAudioSifNoop(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        (void)rdram;
        (void)runtime;
        SET_GPR_S32(ctx, 2, 0);
        ctx->pc = GPR_U32(ctx, 31);
    }

    void applyRumbleRacingOverrides(PS2Runtime &runtime)
    {
        std::cerr << "[rumble] applying game overrides for SLUS_201.74\n";
        runtime.registerFunction(0x001B6100u, &stubAudioSifInit);
        runtime.registerFunction(0x001AB860u, &stubAudioSifWait);
        runtime.registerFunction(0x001ABA00u, &stubAudioSifNoop);
        runtime.registerFunction(0x001B6290u, &stubAudioSifNoop);
#if !PS2X_HAS_FFMPEG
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
