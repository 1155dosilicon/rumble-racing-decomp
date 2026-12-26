// Prototipo do GS na GPU: repete uma gravacao (ver gs_replay.cpp) na CPU e na GPU e compara a imagem de cada vblank.
//   gs_gpu_replay ARQ.gsr [PASSADAS] [IMAGEM.ppm]      a imagem mostra o pior vblank: CPU, GPU e a diferenca
#include "runtime/gs/gs_cpu_backend.h"
#include "runtime/gs/gs_gpu_raster.h"
#include "runtime/gs/ps2_gs_memory.h"
#include "GLFW/glfw3.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>

namespace
{
    constexpr int W = 512, H = 224; // os dois quadros do jogo, nas paginas 0 e 56
    uint32_t ler(const std::vector<uint8_t> &m, uint32_t pagina, int x, int y)
    {
        const uint32_t i = ((pagina + (y >> 5) * 8 + (x >> 6)) * 2048u + GSMem::PageTableC32[0][y & 31][x & 63]) & 0xFFFFFu;
        uint32_t v;
        std::memcpy(&v, m.data() + i * 4u, 4u);
        return v;
    }
    double mediana(std::vector<double> v)
    {
        std::sort(v.begin(), v.end());
        return v.empty() ? 0.0 : v[v.size() / 2];
    }
}

int main(int argc, char **argv)
{
    if (argc < 2)
        return std::fprintf(stderr, "uso: gs_gpu_replay ARQ.gsr [PASSADAS] [IMAGEM.ppm]\n"), 2;
    const uint32_t passadas = argc > 2 ? std::atoi(argv[2]) : 3;
    glfwInit();
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *janela = glfwCreateWindow(64, 64, "gs", nullptr, nullptr);
    if (!janela)
        return std::fprintf(stderr, "sem contexto OpenGL 4.5\n"), 1;
    glfwMakeContextCurrent(janela);
    try
    {
        std::vector<double> cpu, gpu, placa;
        std::vector<std::vector<uint8_t>> a, b;
        uint32_t n = 0;
        GSCpuBackend::Replay(argv[1], 0, passadas, cpu, n, nullptr, &a);
        std::string erro;
        auto raster = GSGpuRaster::Create(erro);
        if (!raster)
            return std::fprintf(stderr, "%s\n", erro.c_str()), 1;
        GSCpuBackend::Replay(argv[1], 0, 0, gpu, n, raster.get(), &b);
        raster->stats = {};
        if (passadas != 0u)
        {
            std::vector<std::vector<uint8_t>> nada;
            GSCpuBackend::Replay(argv[1], 0, passadas, gpu, n, raster.get(), nullptr, &placa);
        }
        const auto &s = raster->stats;
        const double v = double(n) * (passadas + 1);
        std::printf("%s\n  CPU %.2f ms/vblank; com GPU %.2f (a placa em si: %.2f)\n", argv[1], mediana(cpu) / n, mediana(gpu) / n, mediana(placa) / n);
        std::printf("  por vblank: %.1f lotes, %.0f primitivas, %.0f blocos, %.1f primitivas/bloco, %.1f paginas enviadas, %.1f lidas em %.2f esperas\n",
                    s.batches / v, s.prims / v, s.tiles / v, double(s.tilePrims) / std::max<uint64_t>(s.tiles, 1), s.uploadedPages / v, s.readPages / v,
                    s.readbacks / v);
        uint64_t dif = 0, dif1 = 0, dif8 = 0, total = 0, palavras = 0;
        int maior = 0;
        size_t pior = 0;
        uint32_t piorPagina = 0;
        uint64_t piorConta = 0;
        for (size_t f = 0; f < a.size(); ++f)
        {
            for (size_t i = 0; i < a[f].size(); i += 4u)
                palavras += std::memcmp(a[f].data() + i, b[f].data() + i, 4u) != 0;
            for (uint32_t pagina : {0u, 56u})
            {
                uint64_t conta = 0;
                for (int y = 0; y < H; ++y)
                    for (int x = 0; x < W; ++x)
                    {
                        const uint32_t p = ler(a[f], pagina, x, y), q = ler(b[f], pagina, x, y);
                        int d = 0;
                        for (int c = 0; c < 24; c += 8)
                            d = std::max(d, std::abs(int((p >> c) & 255u) - int((q >> c) & 255u)));
                        maior = std::max(maior, d);
                        dif += d != 0, dif1 += d > 1, conta += d > 8, ++total;
                    }
                dif8 += conta;
                if (conta >= piorConta)
                    piorConta = conta, pior = f, piorPagina = pagina;
            }
        }
        std::printf("  pixels diferentes: %.3f%% (mais de 1 nivel: %.4f%%, mais de 8: %.4f%%), maior diferenca %d; palavras da memoria: %.0f por vblank\n",
                    100.0 * dif / total, 100.0 * dif1 / total, 100.0 * dif8 / total, maior, double(palavras) / a.size());
        if (argc > 3)
            if (std::FILE *o = std::fopen(argv[3], "wb"))
            {
                std::fprintf(o, "P6 %d %d 255\n", W, H * 3);
                for (int parte = 0; parte < 3; ++parte)
                    for (int y = 0; y < H; ++y)
                        for (int x = 0; x < W; ++x)
                        {
                            const uint32_t p = ler(a[pior], piorPagina, x, y), q = ler(b[pior], piorPagina, x, y);
                            for (int c = 0; c < 24; c += 8)
                            {
                                const int i = (p >> c) & 255, j = (q >> c) & 255;
                                std::fputc(parte == 0 ? i : parte == 1 ? j : std::min(255, std::abs(i - j) * 16), o);
                            }
                        }
                std::fclose(o);
            }
    }
    catch (const std::exception &e)
    {
        return std::fprintf(stderr, "%s\n", e.what()), 1;
    }
    return 0;
}
