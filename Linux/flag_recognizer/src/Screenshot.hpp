#pragma once
#include <opencv2/opencv.hpp>
#include <string>

namespace flagrec {

// Tira um screenshot a todo o ecrã e devolve-o como uma imagem OpenCV (BGR).
// Deteta automaticamente se estamos em Wayland ou X11 e usa a ferramenta
// externa apropriada (grim / maim / scrot / import).
// Lança std::runtime_error se não encontrar nenhuma ferramenta ou se a
// captura falhar.
cv::Mat captureFullScreen();

}  // namespace flagrec
