#include "FlagMatcher.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace flagrec {

namespace {
// Frações da largura da imagem de consulta que experimentamos como
// largura do "template" em cada escala. Mantemos as frações grandes
// (a bandeira deve ocupar a maior parte da seleção): templates muito
// pequenos são pouco "informativos" (ex: só duas faixas de cor) e
// arranjam correspondências falsas e enganosamente fortes em qualquer
// imagem, mesmo sem relação nenhuma com a bandeira real.
const std::vector<double> kScales = {1.0, 0.9, 0.8, 0.7, 0.6};

// Limite de tamanho para a imagem de consulta antes de comparar. A
// comparação não precisa de alta resolução (as bandeiras de referência já
// são pequenas) e sem isto uma seleção feita num ecrã grande pode demorar
// dezenas de segundos a comparar com as 255 bandeiras.
constexpr int kMaxQueryDim = 200;
}  // namespace

FlagMatcher::FlagMatcher(const std::string& flagsDir, const std::string& namesCsv) {
    std::ifstream csv(namesCsv);
    if (!csv) {
        throw std::runtime_error("Não foi possível abrir '" + namesCsv + "'.");
    }

    std::string line;
    while (std::getline(csv, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string code, name;
        if (!std::getline(ss, code, ',')) continue;
        if (!std::getline(ss, name)) continue;

        fs::path imgPath = fs::path(flagsDir) / (code + ".png");
        if (!fs::exists(imgPath)) continue;

        cv::Mat img = cv::imread(imgPath.string(), cv::IMREAD_COLOR);
        if (img.empty()) continue;

        Entry e;
        e.code = code;
        e.name = name;
        e.image = img;
        entries_.push_back(std::move(e));
    }

    if (entries_.empty()) {
        throw std::runtime_error("Base de dados de bandeiras vazia — verifica '" +
                                  flagsDir + "' e '" + namesCsv + "'.");
    }
}

double FlagMatcher::matchOne(const cv::Mat& query, const cv::Mat& refImg) const {
    double aspect = static_cast<double>(refImg.cols) / refImg.rows;
    double best = -1.0;

    for (double fracW : kScales) {
        int tw = std::max(8, static_cast<int>(query.cols * fracW));
        int th = std::max(8, static_cast<int>(tw / aspect));
        if (tw > query.cols || th > query.rows) continue;

        cv::Mat templ;
        cv::resize(refImg, templ, cv::Size(tw, th), 0, 0, cv::INTER_AREA);

        cv::Mat result;
        cv::matchTemplate(query, templ, result, cv::TM_CCOEFF_NORMED);
        double minV, maxV;
        cv::minMaxLoc(result, &minV, &maxV);
        best = std::max(best, maxV);
    }

    // Se a imagem de consulta for mais pequena que todas as escalas
    // tentadas (raro), compara-a redimensionada à força, sem procurar
    // posição (fallback simples).
    if (best < -0.5) {
        cv::Mat templ;
        cv::resize(refImg, templ, query.size(), 0, 0, cv::INTER_AREA);
        cv::Mat result;
        cv::matchTemplate(query, templ, result, cv::TM_CCOEFF_NORMED);
        double minV, maxV;
        cv::minMaxLoc(result, &minV, &maxV);
        best = maxV;
    }

    return best;
}

std::vector<Match> FlagMatcher::identify(const cv::Mat& queryIn, int topK) const {
    cv::Mat query = queryIn;
    int longest = std::max(query.cols, query.rows);
    if (longest > kMaxQueryDim) {
        double s = static_cast<double>(kMaxQueryDim) / longest;
        cv::resize(query, query, cv::Size(), s, s, cv::INTER_AREA);
    }

    std::vector<Match> results;
    results.reserve(entries_.size());
    for (const auto& e : entries_) {
        double score = matchOne(query, e.image);
        results.push_back({e.code, e.name, score});
    }

    std::sort(results.begin(), results.end(),
              [](const Match& a, const Match& b) { return a.score > b.score; });

    if (static_cast<int>(results.size()) > topK) {
        results.resize(topK);
    }
    return results;
}

}  // namespace flagrec
