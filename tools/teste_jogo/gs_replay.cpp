// Repete fora do jogo os comandos do GS gravados com a mascara 20000 (ver pad_teste.cpp).
//   gs_replay ARQ.gsr [PASSADAS] [THREADS]      o hash cobre a memoria de video em cada vblank: igual = imagem igual
#include "runtime/gs/gs_cpu_backend.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <exception>

int main(int argc, char **argv)
{
    if (argc < 2)
        return std::fprintf(stderr, "uso: gs_replay ARQ.gsr [PASSADAS] [THREADS]\n"), 2;
    try
    {
        std::vector<double> ms;
        uint32_t vblanks = 0;
        const uint64_t hash = GSCpuBackend::Replay(argv[1], argc > 3 ? std::atoi(argv[3]) : 0, argc > 2 ? std::atoi(argv[2]) : 5, ms, vblanks);
        std::sort(ms.begin(), ms.end());
        std::printf("%s hash %016llx vblanks %u", argv[1], static_cast<unsigned long long>(hash), vblanks);
        if (!ms.empty() && vblanks != 0u)
            std::printf(" ms/vblank: melhor %.2f mediana %.2f", ms.front() / vblanks, ms[ms.size() / 2] / vblanks);
        std::printf("\n");
    }
    catch (const std::exception &error)
    {
        return std::fprintf(stderr, "%s\n", error.what()), 1;
    }
}
