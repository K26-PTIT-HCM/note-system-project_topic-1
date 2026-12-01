#include "StatisticsService.h"

#include <algorithm>
#include <cctype>
#include <sstream>

#include "../models/EncryptedNote.h"

namespace {
// Bỏ dấu câu ASCII ở đầu và cuối từ.
// Ép kiểu unsigned char để tránh lỗi khi gặp byte UTF-8 (tiếng Việt có dấu).
void stripPunctuation(std::string& word) {
    auto isPunct = [](char c) {
        return std::ispunct(static_cast<unsigned char>(c)) != 0;
    };
    while (!word.empty() && isPunct(word.front())) word.erase(word.begin());
    while (!word.empty() && isPunct(word.back())) word.pop_back();
}

void toLowerAscii(std::string& word) {
    for (char& c : word) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
}
}

std::vector<std::string> StatisticsService::tokenize(const std::string& text) {
    std::vector<std::string> words;
    std::istringstream iss(text);
    std::string token;
    while (iss >> token) {
        stripPunctuation(token);
        if (token.empty()) continue;  // token chỉ toàn dấu câu, ví dụ "-"
        toLowerAscii(token);
        words.push_back(token);
    }
    return words;
}

int StatisticsService::countWords(const std::string& text) {
    return static_cast<int>(tokenize(text).size());
}

std::map<std::string, int> StatisticsService::wordFrequency(const std::string& text) {
    std::map<std::string, int> freq;
    for (const std::string& w : tokenize(text)) {
        ++freq[w];
    }
    return freq;
}

std::vector<std::pair<std::string, int>> StatisticsService::topWords(const std::string& text,
                                                                    std::size_t n) {
    const std::map<std::string, int> freq = wordFrequency(text);
    std::vector<std::pair<std::string, int>> items(freq.begin(), freq.end());

    // Sắp xếp: số lần giảm dần; nếu bằng nhau thì theo thứ tự từ điển.
    std::sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    if (items.size() > n) items.resize(n);
    return items;
}

NoteStatistics StatisticsService::analyze(const std::vector<const AbstractNote*>& notes) const {
    NoteStatistics stats;
    std::map<std::string, int> globalFreq;

    for (const AbstractNote* note : notes) {
        if (note == nullptr) continue;
        ++stats.totalNotes;

        // Ghi chú mã hóa: chỉ đếm, không đọc nội dung (đó là bản mã).
        if (dynamic_cast<const EncryptedNote*>(note) != nullptr) {
            ++stats.encryptedNotes;
            continue;
        }

        ++stats.plainNotes;
        const std::string& text = note->getContent();
        for (const std::string& w : tokenize(text)) {
            ++stats.totalWords;
            ++globalFreq[w];
        }
    }

    if (stats.plainNotes > 0) {
        stats.averageWords = static_cast<double>(stats.totalWords) / stats.plainNotes;
    }

    if (!globalFreq.empty()) {
        auto best = std::max_element(globalFreq.begin(), globalFreq.end(),
            [](const auto& a, const auto& b) {
                if (a.second != b.second) return a.second < b.second;
                return a.first > b.first;  // hòa thì lấy từ đứng trước theo thứ tự từ điển
            });
        stats.mostFrequentWord = best->first;
    }

    return stats;
}
