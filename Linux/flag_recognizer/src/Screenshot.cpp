#include "Screenshot.hpp"

#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace flagrec {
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

}  // namespace flagrec
