// Instalador: uma janela que pede a imagem do disco e a pasta, extrai o pacote anexado ao proprio .exe e chama
// montar_jogo.py. O pacote e um .zip no fim do arquivo, seguido do tamanho dele (8 bytes) e de "RRKIT001".
//   instalador.exe /auto IMAGEM PASTA     sem janela, para testes; devolve 0 se deu certo
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

namespace
{
    enum { ID_IMAGEM = 10, ID_PROCURAR, ID_PASTA, ID_MUDAR, ID_INSTALAR, ID_BARRA, ID_TEXTO, ID_ATALHO };
    constexpr UINT WM_PROGRESSO = WM_APP + 1, WM_FIM = WM_APP + 2;
    HWND g_janela;
    HANDLE g_grupo; // encerra o que estiver compilando se a janela fechar
    bool g_ocupado = false, g_pronto = false;
    std::wstring g_erro;
    fs::path g_destino;

    std::wstring largo(const std::string &s)
    {
        std::wstring w(MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), int(w.size()));
        return w;
    }
    void avisar(int n, const std::wstring &texto)
    {
        if (g_janela)
            SendMessageW(g_janela, WM_PROGRESSO, n, reinterpret_cast<LPARAM>(texto.c_str()));
    }

    // Roda um programa sem janela; linha recebe cada linha da saida. Devolve o codigo de saida.
    template <typename Fn>
    DWORD rodar(std::wstring comando, const fs::path &pasta, Fn &&linha)
    {
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        HANDLE ler, escrever;
        CreatePipe(&ler, &escrever, &sa, 0);
        SetHandleInformation(ler, HANDLE_FLAG_INHERIT, 0);
        STARTUPINFOW si{sizeof(si)};
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdOutput = si.hStdError = escrever;
        PROCESS_INFORMATION pi{};
        const BOOL ok = CreateProcessW(nullptr, comando.data(), nullptr, nullptr, TRUE,
                                       CREATE_NO_WINDOW | CREATE_SUSPENDED | BELOW_NORMAL_PRIORITY_CLASS, nullptr, pasta.c_str(), &si, &pi);
        CloseHandle(escrever);
        if (!ok)
        {
            CloseHandle(ler);
            return DWORD(-1);
        }
        AssignProcessToJobObject(g_grupo, pi.hProcess);
        ResumeThread(pi.hThread);
        std::string resto;
        char bloco[4096];
        for (DWORD n = 0; ReadFile(ler, bloco, sizeof(bloco), &n, nullptr) && n != 0;)
        {
            resto.append(bloco, n);
            for (size_t fim; (fim = resto.find('\n')) != std::string::npos; resto.erase(0, fim + 1))
                linha(resto.substr(0, fim > 0 && resto[fim - 1] == '\r' ? fim - 1 : fim));
        }
        if (!resto.empty())
            linha(resto);
        WaitForSingleObject(pi.hProcess, INFINITE);
        DWORD codigo = 1;
        GetExitCodeProcess(pi.hProcess, &codigo);
        CloseHandle(ler);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return codigo;
    }

    bool extrairPacote(const fs::path &zip)
    {
        wchar_t eu[32768];
        GetModuleFileNameW(nullptr, eu, 32768);
        std::ifstream in(fs::path(eu), std::ios::binary);
        uint64_t tamanho = 0;
        char marca[8];
        in.seekg(-16, std::ios::end);
        const auto fim = in.tellg();
        in.read(reinterpret_cast<char *>(&tamanho), 8);
        in.read(marca, 8);
        if (!in || memcmp(marca, "RRKIT001", 8) != 0 || tamanho > uint64_t(fim))
            return false;
        in.seekg(std::streamoff(fim) - std::streamoff(tamanho));
        std::ofstream out(zip, std::ios::binary);
        std::vector<char> bloco(1 << 20);
        while (tamanho != 0 && in)
        {
            const auto n = std::min<uint64_t>(tamanho, bloco.size());
            in.read(bloco.data(), std::streamsize(n));
            out.write(bloco.data(), std::streamsize(n));
            tamanho -= n;
        }
        return in.good() && out.good();
    }

    void criarAtalho(const fs::path &destino)
    {
        CoInitialize(nullptr);
        IShellLinkW *link = nullptr;
        PWSTR mesa = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, reinterpret_cast<void **>(&link))) &&
            SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Desktop, 0, nullptr, &mesa)))
        {
            link->SetPath((destino / L"Rumble Racing.exe").c_str());
            link->SetWorkingDirectory(destino.c_str());
            IPersistFile *arquivo = nullptr;
            if (SUCCEEDED(link->QueryInterface(IID_IPersistFile, reinterpret_cast<void **>(&arquivo))))
            {
                arquivo->Save((fs::path(mesa) / L"Rumble Racing (alpha).lnk").c_str(), TRUE);
                arquivo->Release();
            }
        }
        if (link)
            link->Release();
        CoTaskMemFree(mesa);
        CoUninitialize();
    }

    // Vazio quando deu certo.
    std::wstring instalar(const std::wstring &imagem, const fs::path &destino, bool atalho)
    {
        std::error_code e;
        // Uma pasta nova e so nossa: no fim ela e apagada inteira.
        const fs::path obra = destino / (L"_montagem_" + std::to_wstring(GetCurrentProcessId()));
        fs::create_directories(destino, e);
        if (!fs::create_directory(obra, e))
            return L"Não consegui criar a pasta de instalação. Escolha outra.";
        ULARGE_INTEGER livre{};
        if (GetDiskFreeSpaceExW(destino.c_str(), &livre, nullptr, nullptr) && livre.QuadPart < (2500ull << 20))
        {
            fs::remove_all(obra, e);
            return L"Falta espaço: a instalação precisa de 2,5 GB livres (o jogo pronto ocupa cerca de 600 MB).";
        }
        avisar(1, L"Preparando...");
        const fs::path zip = obra / L"kit.zip";
        std::wstring ultima;
        std::ofstream registro(destino / L"instalacao.log", std::ios::binary);
        bool ok = extrairPacote(zip);
        if (!ok)
            ultima = L"O instalador está incompleto. Baixe de novo.";
        wchar_t sistema[MAX_PATH];
        GetSystemDirectoryW(sistema, MAX_PATH);
        if (ok && rodar(L"\"" + std::wstring(sistema) + L"\\tar.exe\" -xf kit.zip", obra, [&](const std::string &l) { registro << l << "\n"; }) != 0)
        {
            ok = false;
            ultima = L"Não consegui extrair o pacote. É preciso Windows 10 (1903) ou mais novo.";
        }
        if (ok)
        {
            const std::wstring comando = L"\"" + (obra / L"python" / L"python.exe").wstring() + L"\" -I -X utf8 montar_jogo.py \"" + imagem + L"\" \"" + destino.wstring() +
                                         (destino.has_filename() ? L"\"" : L"\\\""); // "C:\x\" exige a barra final dobrada
            const DWORD codigo = rodar(comando, obra, [&](const std::string &l)
                                       {
                                           registro << l << std::endl;
                                           if (!l.empty() && l[0] == '@')
                                               avisar(atoi(l.c_str() + 1), largo(l.substr(std::min(l.size(), l.find(' ') + 1))));
                                           else if (!l.empty())
                                               ultima = largo(l);
                                       });
            ok = codigo == 0;
            if (!ok && ultima.empty())
                ultima = L"A montagem parou sem explicação (o antivírus pode ter bloqueado o compilador).";
        }
        registro.close();
        // O antivirus pode segurar um arquivo recem-criado por um instante.
        for (int i = 0; i < 10 && fs::exists(obra, e); ++i, Sleep(300))
            fs::remove_all(obra, e);
        if (!ok)
            return ultima;
        if (atalho)
            criarAtalho(destino);
        return {};
    }

    std::wstring texto(int id)
    {
        wchar_t b[4096];
        GetDlgItemTextW(g_janela, id, b, 4096);
        return b;
    }
    void ativar(bool sim)
    {
        for (int id : {ID_IMAGEM, ID_PROCURAR, ID_PASTA, ID_MUDAR, ID_INSTALAR, ID_ATALHO})
            EnableWindow(GetDlgItem(g_janela, id), sim);
    }

    LRESULT CALLBACK mensagens(HWND w, UINT m, WPARAM a, LPARAM b)
    {
        switch (m)
        {
        case WM_COMMAND:
            if (LOWORD(a) == ID_PROCURAR)
            {
                wchar_t arquivo[32768] = L"";
                OPENFILENAMEW o{sizeof(o)};
                o.hwndOwner = w;
                o.lpstrFilter = L"Imagem do disco (*.iso; *.bin; *.cue)\0*.iso;*.bin;*.cue\0Todos os arquivos\0*.*\0";
                o.lpstrFile = arquivo;
                o.nMaxFile = 32768;
                o.lpstrTitle = L"Escolha a imagem do seu disco de Rumble Racing (USA)";
                o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
                if (GetOpenFileNameW(&o))
                    SetDlgItemTextW(w, ID_IMAGEM, arquivo);
            }
            else if (LOWORD(a) == ID_MUDAR)
            {
                BROWSEINFOW bi{};
                bi.hwndOwner = w;
                bi.lpszTitle = L"Onde instalar? Uma pasta \"Rumble Racing\" será criada dentro da escolhida.";
                bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
                if (PIDLIST_ABSOLUTE id = SHBrowseForFolderW(&bi))
                {
                    wchar_t p[MAX_PATH];
                    if (SHGetPathFromIDListW(id, p))
                        SetDlgItemTextW(w, ID_PASTA, (fs::path(p) / L"Rumble Racing").c_str());
                    CoTaskMemFree(id);
                }
            }
            else if (LOWORD(a) == ID_INSTALAR)
            {
                if (g_pronto)
                {
                    ShellExecuteW(w, L"open", (g_destino / L"Rumble Racing.exe").c_str(), nullptr, g_destino.c_str(), SW_SHOWNORMAL);
                    DestroyWindow(w);
                    break;
                }
                const std::wstring imagem = texto(ID_IMAGEM);
                g_destino = texto(ID_PASTA);
                if (imagem.empty() || !g_destino.is_absolute())
                {
                    MessageBoxW(w, L"Escolha a imagem do disco e a pasta de instalação.", L"Rumble Racing", MB_ICONINFORMATION);
                    break;
                }
                g_ocupado = true;
                ativar(false);
                const bool atalho = IsDlgButtonChecked(w, ID_ATALHO) == BST_CHECKED;
                std::thread([=]()
                            {
                                g_erro = instalar(imagem, g_destino, atalho);
                                PostMessageW(g_janela, WM_FIM, 0, 0);
                            }).detach();
            }
            break;
        case WM_PROGRESSO:
            SendDlgItemMessageW(w, ID_BARRA, PBM_SETPOS, a, 0);
            SetDlgItemTextW(w, ID_TEXTO, reinterpret_cast<const wchar_t *>(b));
            break;
        case WM_FIM:
            g_ocupado = false;
            if (g_erro.empty())
            {
                g_pronto = true;
                SetDlgItemTextW(w, ID_TEXTO, L"Pronto! Divirta-se, e conte o que achar de errado.");
                SetDlgItemTextW(w, ID_INSTALAR, L"Jogar");
                EnableWindow(GetDlgItem(w, ID_INSTALAR), TRUE);
                break;
            }
            ativar(true);
            SendDlgItemMessageW(w, ID_BARRA, PBM_SETPOS, 0, 0);
            SetDlgItemTextW(w, ID_TEXTO, L"Não deu certo.");
            MessageBoxW(w, (g_erro + L"\n\nOs detalhes estão em:\n" + (g_destino / L"instalacao.log").wstring()).c_str(), L"Rumble Racing", MB_ICONERROR);
            break;
        case WM_CLOSE:
            if (g_ocupado && MessageBoxW(w, L"A instalação ainda não terminou. Parar?", L"Rumble Racing", MB_YESNO | MB_ICONQUESTION) != IDYES)
                break;
            DestroyWindow(w);
            break;
        case WM_CTLCOLORSTATIC:
            SetBkMode(reinterpret_cast<HDC>(a), TRANSPARENT);
            return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProcW(w, m, a, b);
        }
        return 0;
    }
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int)
{
    g_grupo = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limite{};
    limite.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    SetInformationJobObject(g_grupo, JobObjectExtendedLimitInformation, &limite, sizeof(limite));
    int n = 0;
    wchar_t **arg = CommandLineToArgvW(GetCommandLineW(), &n);
    if (n == 4 && std::wstring(arg[1]) == L"/auto")
        return instalar(arg[2], arg[3], false).empty() ? 0 : 1;

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    INITCOMMONCONTROLSEX cc{sizeof(cc), ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&cc);
    WNDCLASSW c{};
    c.lpfnWndProc = mensagens;
    c.hInstance = inst;
    c.lpszClassName = L"RumbleInstalador";
    c.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    c.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    c.hIcon = LoadIconW(nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
    RegisterClassW(&c);
    const int dpi = GetDpiForSystem();
    const auto d = [&](int v) { return MulDiv(v, dpi, 96); };
    const DWORD estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r{0, 0, d(560), d(330)};
    AdjustWindowRect(&r, estilo, FALSE);
    g_janela = CreateWindowW(c.lpszClassName, L"Rumble Racing no PC - alpha 0.1", estilo, CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left,
                             r.bottom - r.top, nullptr, nullptr, inst, nullptr);
    HFONT fonte = CreateFontW(-d(12), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    const auto por = [&](const wchar_t *classe, const wchar_t *t, DWORD s, int x, int y, int l, int a, int id, DWORD ex = 0)
    {
        HWND h = CreateWindowExW(ex, classe, t, WS_CHILD | WS_VISIBLE | s, d(x), d(y), d(l), d(a), g_janela, reinterpret_cast<HMENU>(INT_PTR(id)), inst, nullptr);
        SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(fonte), TRUE);
    };
    PWSTR local = nullptr;
    SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local);
    const std::wstring padrao = (fs::path(local) / L"Rumble Racing").wstring();
    CoTaskMemFree(local);
    por(L"STATIC", L"Este instalador não contém o jogo. Ele monta a versão de PC a partir da imagem (.iso ou .bin) do seu próprio disco de "
                   L"Rumble Racing (USA), SLUS-201.74. A montagem leva alguns minutos e usa bastante o processador.", 0, 20, 16, 520, 50, 0);
    por(L"STATIC", L"Imagem do disco:", 0, 20, 78, 520, 18, 0);
    por(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 20, 98, 410, 24, ID_IMAGEM, WS_EX_CLIENTEDGE);
    por(L"BUTTON", L"Procurar...", WS_TABSTOP, 440, 97, 100, 26, ID_PROCURAR);
    por(L"STATIC", L"Instalar em:", 0, 20, 134, 520, 18, 0);
    por(L"EDIT", padrao.c_str(), WS_TABSTOP | ES_AUTOHSCROLL, 20, 154, 410, 24, ID_PASTA, WS_EX_CLIENTEDGE);
    por(L"BUTTON", L"Mudar...", WS_TABSTOP, 440, 153, 100, 26, ID_MUDAR);
    por(L"BUTTON", L"Criar atalho na área de trabalho", WS_TABSTOP | BS_AUTOCHECKBOX, 20, 190, 400, 22, ID_ATALHO);
    CheckDlgButton(g_janela, ID_ATALHO, BST_CHECKED);
    por(PROGRESS_CLASSW, L"", 0, 20, 226, 520, 18, ID_BARRA);
    por(L"STATIC", L"", 0, 20, 250, 520, 20, ID_TEXTO);
    por(L"BUTTON", L"Instalar", WS_TABSTOP | BS_DEFPUSHBUTTON, 420, 284, 120, 30, ID_INSTALAR);
    ShowWindow(g_janela, SW_SHOWNORMAL);
    for (MSG msg; GetMessageW(&msg, nullptr, 0, 0) > 0;)
        if (!IsDialogMessageW(g_janela, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    return 0;
}
