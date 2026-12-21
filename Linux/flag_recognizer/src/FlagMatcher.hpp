#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

namespace flagrec {

struct Match {
    std::string code;  // código ISO (ex: "pt")
    std::string name;  // nome do país em inglês (ex: "Portugal")
    double score;       // quanto maior, mais parecido (tipicamente 0–1)
};

// Carrega uma base de dados de bandeiras (imagens + nomes) e identifica
// qual delas aparece dentro de uma imagem de consulta (ex: uma seleção de
// um screenshot).
//
// Método: para cada bandeira de referência, experimenta várias escalas e
// usa correlação cruzada normalizada (cv::matchTemplate) para encontrar a
// melhor posição onde essa bandeira encaixa dentro da imagem de consulta.
// Isto tolera alguma margem/fundo à volta da bandeira na seleção do
// utilizador (ao contrário de comparar só a cor média da imagem toda).
//
// Mesmo assim, isto NÃO é reconhecimento "inteligente": é comparação de
// padrão de cor/forma, por isso bandeiras muito parecidas (Indonésia/
// Mónaco, Roménia/Chade, Países Baixos/Luxemburgo...) podem ser
// confundidas, e fundos muito "ocupados" à volta da bandeira prejudicam
// a deteção. Ver o README para ideias de como melhorar a precisão.
class FlagMatcher {
public:
    // flagsDir: pasta com ficheiros <codigo>.png
    // namesCsv: ficheiro "codigo,Nome em Inglês" (uma linha por bandeira)
    FlagMatcher(const std::string& flagsDir, const std::string& namesCsv);

    // Devolve as melhores 'topK' correspondências, da melhor para a pior.
    std::vector<Match> identify(const cv::Mat& query, int topK = 3) const;

    size_t databaseSize() const { return entries_.size(); }

private:
    struct Entry {
        std::string code;
        std::string name;
        cv::Mat image;  // imagem de referência (BGR), tamanho original pequeno
    };

    double matchOne(const cv::Mat& query, const cv::Mat& refImg) const;

    std::vector<Entry> entries_;
};

}  // namespace flagrec
