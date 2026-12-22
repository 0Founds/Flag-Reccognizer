#include <algorithm>
#include <iostream>
#include <opencv2/opencv.hpp>
#include <sstream>
#include <string>
#include <vector>

#include "FlagMatcher.hpp"
#include "Screenshot.hpp"

using namespace flagrec;

namespace {

void printUsage(const char* prog) {
    std::cout
        << "Uso: " << prog << " [opções]\n\n"
        << "Modo normal: tira um screenshot, abre uma janela para selecionares\n"
        << "a bandeira com o rato, e diz-te o país.\n\n"
        << "Opções:\n"
        << "  --image <ficheiro>   usa este ficheiro em vez de tirar um screenshot\n"
        << "  --no-select          não abre a janela de seleção; usa a imagem toda\n"
        << "  --rect x,y,w,h       usa este retângulo em vez de seleção interativa\n"
        << "  --no-gui             não mostra nenhuma janela (precisa de --no-select\n"
        << "                       ou --rect); útil para scripts/testes\n"
        << "  --data <pasta>       pasta com os dados (default: ./data)\n"
        << "  --top <N>            mostra as N melhores hipóteses (default: 3)\n"
        << "  --list               lista todos os países na base de dados e sai\n"
        << "  --help               mostra esta ajuda\n";
}

bool parseRect(const std::string& s, cv::Rect& out) {
    std::vector<int> vals;
    std::stringstream ss(s);
    std::string tok;
    while (std::getline(ss, tok, ',')) {
        try {
            vals.push_back(std::stoi(tok));
        } catch (...) {
            return false;
        }
    }
    if (vals.size() != 4) return false;
    out = cv::Rect(vals[0], vals[1], vals[2], vals[3]);
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    std::string imagePath;
    std::string dataDir = "data";
    std::string rectStr;
    bool noSelect = false;
    bool noGui = false;
    bool listOnly = false;
    int topK = 3;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--image" && i + 1 < argc) {
            imagePath = argv[++i];
        } else if (arg == "--no-select") {
            noSelect = true;
        } else if (arg == "--rect" && i + 1 < argc) {
            rectStr = argv[++i];
        } else if (arg == "--no-gui") {
            noGui = true;
        } else if (arg == "--data" && i + 1 < argc) {
            dataDir = argv[++i];
        } else if (arg == "--top" && i + 1 < argc) {
            topK = std::stoi(argv[++i]);
        } else if (arg == "--list") {
            listOnly = true;
        } else {
            std::cerr << "Opção desconhecida: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (noGui && !noSelect && rectStr.empty()) {
        std::cerr << "--no-gui precisa também de --no-select ou --rect (não há "
                     "janela para selecionares nada).\n";
        return 1;
    }

    try {
        FlagMatcher matcher(dataDir + "/flags", dataDir + "/countries.csv");

        if (listOnly) {
            std::cout << matcher.databaseSize() << " bandeiras na base de dados.\n";
            return 0;
        }

        std::cerr << "[info] " << matcher.databaseSize() << " bandeiras carregadas.\n";

        cv::Mat screen;
        if (!imagePath.empty()) {
            screen = cv::imread(imagePath, cv::IMREAD_COLOR);
            if (screen.empty()) {
                std::cerr << "Não foi possível ler a imagem: " << imagePath << "\n";
                return 1;
            }
        } else {
            std::cerr << "[info] A tirar screenshot...\n";
            screen = captureFullScreen();
        }

        cv::Mat flagRegion;

        if (!rectStr.empty()) {
            cv::Rect r;
            if (!parseRect(rectStr, r)) {
                std::cerr << "--rect inválido, usa x,y,w,h (ex: 100,50,300,200)\n";
                return 1;
            }
            r &= cv::Rect(0, 0, screen.cols, screen.rows);
            if (r.width <= 0 || r.height <= 0) {
                std::cerr << "Retângulo fora da imagem.\n";
                return 1;
            }
            flagRegion = screen(r).clone();
        } else if (noSelect) {
            flagRegion = screen;
        } else {
            cv::Mat display = screen;
            double maxDim = 1400.0;
            double scale = 1.0;
            if (std::max(display.cols, display.rows) > maxDim) {
                scale = maxDim / std::max(display.cols, display.rows);
                cv::resize(display, display, cv::Size(), scale, scale, cv::INTER_AREA);
            }

            std::cout << "Seleciona a bandeira na janela e carrega em ENTER "
                         "(ESC cancela).\n";
            cv::Rect roi = cv::selectROI("Seleciona a bandeira", display, false, false);
            cv::destroyWindow("Seleciona a bandeira");

            if (roi.width <= 0 || roi.height <= 0) {
                std::cerr << "Nenhuma seleção feita.\n";
                return 1;
            }

            cv::Rect fullRoi(static_cast<int>(roi.x / scale), static_cast<int>(roi.y / scale),
                              static_cast<int>(roi.width / scale),
                              static_cast<int>(roi.height / scale));
            fullRoi &= cv::Rect(0, 0, screen.cols, screen.rows);
            if (fullRoi.width <= 0 || fullRoi.height <= 0) {
                std::cerr << "Seleção inválida.\n";
                return 1;
            }
            flagRegion = screen(fullRoi).clone();
        }

        auto matches = matcher.identify(flagRegion, std::max(topK, 1));

        std::cout << "\nPaís identificado: " << matches[0].name << "\n";
        if (matches.size() > 1) {
            std::cout << "(outras hipóteses: ";
            for (size_t i = 1; i < matches.size(); ++i) {
                std::cout << matches[i].name;
                if (i + 1 < matches.size()) std::cout << ", ";
            }
            std::cout << ")\n";
        }

        if (!noGui) {
            cv::imshow("Bandeira selecionada", flagRegion);
            std::cout << "Carrega numa tecla na janela da imagem para sair.\n";
            cv::waitKey(0);
        }

    } catch (const std::exception& ex) {
        std::cerr << "Erro: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
