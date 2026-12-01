#ifndef STATISTICSSERVICE_H
#define STATISTICSSERVICE_H

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "../models/AbstractNote.h"

struct NoteStatistics {
    int totalNotes = 0;
    int encryptedNotes = 0;
    int plainNotes = 0;
    int totalWords = 0;             // chỉ tính ghi chú thường (không đọc nội dung mã hóa)
    double averageWords = 0.0;      // totalWords / plainNotes
    std::string mostFrequentWord;   // rỗng nếu không có từ nào
};

class StatisticsService {
public:
    // Các hàm xử lý chuỗi (không phụ thuộc trạng thái).
    // Từ được tách theo khoảng trắng; dấu câu ASCII ở đầu/cuối bị bỏ;
    // chữ ASCII được chuyển về chữ thường.
    static std::vector<std::string> tokenize(const std::string& text);
    static int countWords(const std::string& text);
    static std::map<std::string, int> wordFrequency(const std::string& text);
    static std::vector<std::pair<std::string, int>> topWords(const std::string& text, std::size_t n);

    // Thống kê trên danh sách ghi chú.
    // Ghi chú mã hóa (EncryptedNote) được đếm nhưng nội dung không được đọc.
    NoteStatistics analyze(const std::vector<const AbstractNote*>& notes) const;
};

#endif
