#include "Screenshot.hpp"

#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#include <filesystem>
#endif

namespace flagrec {

#ifdef _WIN32

// Windows: captura o ecrã diretamente com a API do Windows (GDI),
// sem precisar de nenhuma ferramenta externa.
cv::Mat captureFullScreen() {
    int screenW = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int screenH = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    int screenX = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int screenY = GetSystemMetrics(SM_YVIRTUALSCREEN);

    HDC hScreenDC = GetDC(NULL);
    if (!hScreenDC) {
        throw std::runtime_error("GetDC falhou ao tentar tirar o screenshot.");
    }
    HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, screenW, screenH);
    HBITMAP hOldBitmap = static_cast<HBITMAP>(SelectObject(hMemoryDC, hBitmap));

    BitBlt(hMemoryDC, 0, 0, screenW, screenH, hScreenDC, screenX, screenY,
           SRCCOPY | CAPTUREBLT);

    BITMAPINFOHEADER bi{};
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = screenW;
    bi.biHeight = -screenH;  // negativo = top-down, evita a imagem invertida
    bi.biPlanes = 1;
    bi.biBitCount = 24;      // 24 bits = BGR, a mesma ordem que o OpenCV usa
    bi.biCompression = BI_RGB;

    cv::Mat mat(screenH, screenW, CV_8UC3);
    int copied = GetDIBits(hMemoryDC, hBitmap, 0, screenH, mat.data,
                            reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS);

    SelectObject(hMemoryDC, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hMemoryDC);
    ReleaseDC(NULL, hScreenDC);

    if (copied == 0 || mat.empty()) {
        throw std::runtime_error("Falha ao capturar o ecrã (GetDIBits).");
    }
    return mat;
}

#else

namespace fs = std::filesystem;
namespace {

bool commandExists(const std::string& cmd) {
    std::string check = "command -v " + cmd + " > /dev/null 2>&1";
    return std::system(check.c_str()) == 0;
}

bool isWayland() {
    const char* waylandDisplay = std::getenv("WAYLAND_DISPLAY");
    const char* sessionType = std::getenv("XDG_SESSION_TYPE");
    if (waylandDisplay && *waylandDisplay) return true;
    if (sessionType && std::string(sessionType) == "wayland") return true;
    return false;
}

}  // namespace

// Linux: não há uma única API universal de captura de ecrã, por isso
// usamos a ferramenta de linha de comandos apropriada ao display server.
cv::Mat captureFullScreen() {
    const std::string tmpPath = "/tmp/flagrec_capture.png";
    std::error_code ec;
    fs::remove(tmpPath, ec);

    std::string cmd;
    if (isWayland()) {
        // grim fala diretamente o protocolo zwlr_screencopy_manager_v1,
        // suportado por niri, Sway, Hyprland, River, Wayfire, etc.
        if (commandExists("grim")) {
            cmd = "grim \"" + tmpPath + "\"";
        } else {
            throw std::runtime_error(
                "Não encontrei nenhuma ferramenta de captura para Wayland.\n"
                "Instala 'grim' (funciona em niri, Sway, Hyprland, River, "
                "Wayfire...), ou usa a ferramenta de screenshot do teu "
                "ambiente e corre este programa com --image <ficheiro>.");
        }
    } else {
        if (commandExists("maim")) {
            cmd = "maim \"" + tmpPath + "\"";
        } else if (commandExists("scrot")) {
            cmd = "scrot \"" + tmpPath + "\"";
        } else if (commandExists("import")) {
            cmd = "import -window root \"" + tmpPath + "\"";
        } else {
            throw std::runtime_error(
                "Não encontrei nenhuma ferramenta de captura para X11.\n"
                "Instala 'maim', 'scrot' ou 'imagemagick' (fornece 'import'), "
                "ou usa --image <ficheiro>.");
        }
    }

    int ret = std::system(cmd.c_str());
    if (ret != 0 || !fs::exists(tmpPath)) {
        throw std::runtime_error("Falha ao tirar o screenshot (comando: " + cmd + ")");
    }

    cv::Mat img = cv::imread(tmpPath, cv::IMREAD_COLOR);
    fs::remove(tmpPath, ec);

    if (img.empty()) {
        throw std::runtime_error("O screenshot foi tirado mas a imagem não pôde ser lida.");
    }
    return img;
}

#endif  // _WIN32

}  // namespace flagrec
