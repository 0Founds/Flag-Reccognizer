#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

namespace flagrec {

struct Match {
    std::string code; 
    std::string name;  
    double score;       
};
class FlagMatcher {
public:
    FlagMatcher(const std::string& flagsDir, const std::string& namesCsv);
    std::vector<Match> identify(const cv::Mat& query, int topK = 3) const;
    size_t databaseSize() const { return entries_.size(); }
private:
    struct Entry {
        std::string code;
        std::string name;
        cv::Mat image; 
    };
    double matchOne(const cv::Mat& query, const cv::Mat& refImg) const;
    std::vector<Entry> entries_;
};
} 
