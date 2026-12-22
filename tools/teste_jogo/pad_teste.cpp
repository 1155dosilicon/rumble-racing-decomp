// Substitui PSPadBackend no executavel de teste: o controle da porta 1 vem do arquivo
// indicado por RUMBLE_PAD, com "MASCARA [LX LY RX RY]" (mascara em hex, eixos 0-255, centro 128).
// RUMBLE_FILME=PAYOFF.FLM (ou CREDITS.FLM) toca esse video no lugar da INTRO.
#include "game_overrides.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/ps2_pad.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

void sub_001B9420_0x1b9420(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);

namespace
{
    void tocarOutroFilme(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const char *original = reinterpret_cast<const char *>(rdram + (GPR_U32(ctx, 4) & PS2_RAM_MASK));
        if (std::strstr(original, "INTRO.FLM"))
        {
            const std::string caminho = std::string("\\DATA\\ABOUTEA\\") + std::getenv("RUMBLE_FILME");
            const uint32_t destino = runtime->guestMalloc(static_cast<uint32_t>(caminho.size()) + 1u, 16u);
            std::fprintf(stderr, "[teste] %s -> %s\n", original, caminho.c_str());
            std::memcpy(rdram + (destino & PS2_RAM_MASK), caminho.c_str(), caminho.size() + 1u);
            SET_GPR_U32(ctx, 4, destino);
        }
        sub_001B9420_0x1b9420(rdram, ctx, runtime);
    }

    void aplicar(PS2Runtime &runtime)
    {
        if (std::getenv("RUMBLE_FILME"))
            runtime.registerFunction(0x001B9420u, &tocarOutroFilme);
    }
}

PS2_REGISTER_GAME_OVERRIDE("Rumble Racing (teste)", "SLUS_201.74", 0x00100008u, 0u, &aplicar)

bool PSPadBackend::readState(int port, int slot, uint8_t *data, size_t size)
{
    if (!data || size < 32)
        return false;
    std::memset(data, 0, 32);
    data[0] = 0x01;
    data[1] = 0x73;
    data[2] = data[3] = 0xFF;
    data[4] = data[5] = data[6] = data[7] = 0x80;
    const char *path = std::getenv("RUMBLE_PAD");
    if (slot != 0 || port != 0 || !path)
        return true;

    static unsigned mask = 0, lx = 128, ly = 128, rx = 128, ry = 128;
    // Nas esperas o jogo le o controle sem parar; abrir o arquivo toda vez o deixava a 2 vsyncs/s.
    static std::chrono::steady_clock::time_point next{};
    const auto now = std::chrono::steady_clock::now();
    if (std::FILE *file = now >= next ? std::fopen(path, "rb") : nullptr)
    {
        next = now + std::chrono::milliseconds(8);
        unsigned m = 0, a = 128, b = 128, c = 128, d = 128;
        // Arquivo vazio = esta sendo reescrito; mantem o ultimo valor.
        if (std::fscanf(file, "%x %u %u %u %u", &m, &a, &b, &c, &d) >= 1)
            mask = m, lx = a, ly = b, rx = c, ry = d;
        std::fclose(file);
    }
    data[2] = static_cast<uint8_t>(~mask);
    data[3] = static_cast<uint8_t>(~mask >> 8);
    data[4] = static_cast<uint8_t>(rx);
    data[5] = static_cast<uint8_t>(ry);
    data[6] = static_cast<uint8_t>(lx);
    data[7] = static_cast<uint8_t>(ly);
    return true;
}
