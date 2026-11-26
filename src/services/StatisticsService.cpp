#include "StatisticsService.h"
#include <sstream>
#include <map>
#include <cctype>

// Đếm số từ: istringstream với >> tự bỏ qua mọi khoảng trắng, tab, xuống dòng.
int demSoTu(const std::string& text) {
    std::istringstream iss(text);
    std::string word;
    int count = 0;
    while (iss >> word) {
        count++;
    }
    return count;
}

int demKyTuKhongKhoangTrang(const std::string& text) {
    int count = 0;
    for (size_t i = 0; i < text.size(); i++) {
        if (!std::isspace((unsigned char)text[i])) {
            count++;
        }
    }
    return count;
}

int tongSoTu(const std::vector<std::string>& contents) {
    int total = 0;
    for (size_t i = 0; i < contents.size(); i++) {
        total += demSoTu(contents[i]);
    }
    return total;
}

double trungBinhSoTu(const std::vector<std::string>& contents) {
    if (contents.empty()) {
        return 0.0;                       // tránh chia cho 0
    }
    return (double)tongSoTu(contents) / contents.size();
}

// Dùng map<string,int> để đếm tần suất, không phân biệt hoa/thường.
std::string tuXuatHienNhieuNhat(const std::vector<std::string>& contents) {
    std::map<std::string, int> freq;
    for (size_t i = 0; i < contents.size(); i++) {
        std::istringstream iss(contents[i]);
        std::string word;
        while (iss >> word) {
            for (size_t k = 0; k < word.size(); k++) {
                word[k] = (char)std::tolower((unsigned char)word[k]);
            }
            freq[word]++;
        }
    }
    std::string best = "";
    int bestCount = 0;
    for (std::map<std::string, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        if (it->second > bestCount) {
            bestCount = it->second;
            best = it->first;
        }
    }
    return best;
}
