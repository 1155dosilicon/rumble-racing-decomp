// Substitui PSPadBackend no executavel de teste: o controle da porta 1 vem do arquivo
// indicado por RUMBLE_PAD, com "MASCARA [LX LY RX RY]" (mascara em hex, eixos 0-255, centro 128).
#include "runtime/ps2_pad.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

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
    if (std::FILE *file = std::fopen(path, "rb"))
    {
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
