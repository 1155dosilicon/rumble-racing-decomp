// Substitui PSPadBackend no executavel de teste: o controle da porta 1 vem do arquivo
// indicado por RUMBLE_PAD (e o da porta 2, do arquivo de RUMBLE_PAD2, se existir), com "MASCARA [LX LY RX RY]" (mascara em hex, eixos 0-255, centro 128).
// A mascara 10000 nao aperta nada: grava no log um retrato do heap, para procurar vazamentos.
// A mascara 20000 grava 40 vblanks de comandos do GS em gs_1.gsr, gs_2.gsr... (repetir com gs_replay).
// RUMBLE_FILME=PAYOFF.FLM (ou CREDITS.FLM) toca esse video no lugar da INTRO.
#include "game_overrides.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/gs/gs_cpu_backend.h"
#include "runtime/ps2_pad.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define NOGDI
#define NOUSER
#include <windows.h>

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

    // [heap]: blocos em uso e livres; [heap+]: tamanhos que mais cresceram (ou os maiores, na primeira vez).
    void retratarHeap()
    {
        // O proprio retrato nao pode alocar com o heap travado.
        static std::vector<std::pair<size_t, size_t>> blocos(4u << 20u);
        static std::map<size_t, std::pair<long long, long long>> antes;
        const HANDLE heap = GetProcessHeap();
        PROCESS_HEAP_ENTRY e{};
        size_t n = 0, livre = 0, usado = 0;
        HeapLock(heap);
        while (HeapWalk(heap, &e))
        {
            if (e.wFlags & PROCESS_HEAP_ENTRY_BUSY)
            {
                usado += e.cbData;
                if (n < blocos.size())
                    blocos[n++] = {e.cbData, 1u};
            }
            else if (!(e.wFlags & (PROCESS_HEAP_REGION | PROCESS_HEAP_UNCOMMITTED_RANGE)))
                livre += e.cbData;
        }
        HeapUnlock(heap);
        std::map<size_t, std::pair<long long, long long>> agora;
        for (size_t i = 0; i < n; ++i)
        {
            auto &g = agora[blocos[i].first];
            ++g.first;
            g.second += static_cast<long long>(blocos[i].first);
        }
        std::vector<std::pair<long long, size_t>> delta;
        for (const auto &[tamanho, g] : agora)
        {
            const auto velho = antes.find(tamanho);
            delta.push_back({g.second - (velho == antes.end() ? 0 : velho->second.second), tamanho});
        }
        std::sort(delta.rbegin(), delta.rend());
        std::fprintf(stderr, "[heap] em uso %.1f MB em %zu blocos, livre retido %.1f MB\n", usado / 1048576.0, n, livre / 1048576.0);
        for (size_t i = 0; i < delta.size() && i < 14u && delta[i].first > 65536; ++i)
            std::fprintf(stderr, "[heap+] +%.2f MB em blocos de %zu (agora %lld)\n", delta[i].first / 1048576.0, delta[i].second,
                         agora[delta[i].second].first);
        antes = std::move(agora);
    }

    // Mascara nos 32 bits de baixo e os 4 eixos nos de cima.
    void lerControle(const char *path, std::atomic<uint64_t> &estado)
    {
        unsigned mask = 0;
        for (;; std::this_thread::sleep_for(std::chrono::milliseconds(8)))
        {
            std::FILE *file = std::fopen(path, "rb");
            if (!file)
                continue;
            unsigned m = 0, a = 128, b = 128, c = 128, d = 128;
            // Arquivo vazio = esta sendo reescrito; mantem o ultimo valor.
            const bool lido = std::fscanf(file, "%x %u %u %u %u", &m, &a, &b, &c, &d) >= 1;
            std::fclose(file);
            if (!lido)
                continue;
            if ((m & 0x10000u) && !(mask & 0x10000u))
                retratarHeap();
            if ((m & 0x20000u) && !(mask & 0x20000u))
            {
                static int gravacoes = 0;
                GSCpuBackend::RequestRecording(("gs_" + std::to_string(++gravacoes) + ".gsr").c_str(), 40u);
            }
            mask = m;
            estado.store(m | uint64_t(a & 0xFF) << 32 | uint64_t(b & 0xFF) << 40 | uint64_t(c & 0xFF) << 48 | uint64_t(d & 0xFF) << 56,
                         std::memory_order_relaxed);
        }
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
    const char *path = std::getenv(port == 0 ? "RUMBLE_PAD" : "RUMBLE_PAD2");
    if (slot != 0 || port < 0 || port > 1 || !path)
        return true;

    // Numa thread a parte: abrir o arquivo custa ~0,5 ms, e na thread do jogo isso era 6% do tempo dela.
    static std::atomic<uint64_t> estados[2]{0x8080808000000000ull, 0x8080808000000000ull};
    static std::once_flag inicios[2];
    std::atomic<uint64_t> &estado = estados[port];
    std::call_once(inicios[port], [path, &estado]() { std::thread([path, &estado]() { lerControle(path, estado); }).detach(); });
    const uint64_t lido = estado.load(std::memory_order_relaxed);
    const unsigned mask = static_cast<unsigned>(lido), lx = lido >> 32 & 0xFF, ly = lido >> 40 & 0xFF, rx = lido >> 48 & 0xFF, ry = lido >> 56;
    data[2] = static_cast<uint8_t>(~mask);
    data[3] = static_cast<uint8_t>(~mask >> 8);
    data[4] = static_cast<uint8_t>(rx);
    data[5] = static_cast<uint8_t>(ry);
    data[6] = static_cast<uint8_t>(lx);
    data[7] = static_cast<uint8_t>(ly);
    return true;
}
