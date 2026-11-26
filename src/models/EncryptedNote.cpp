#include "EncryptedNote.h"
#include <functional>

std::string EncryptedNote::encrypt(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = (char)((unsigned char)result[i] + SHIFT);   // unsigned char: tự quay vòng 0..255
    }
    return result;
}

std::string EncryptedNote::decrypt(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = (char)((unsigned char)result[i] - SHIFT);
    }
    return result;
}

EncryptedNote::EncryptedNote(std::string t, std::string plainContent, std::string password)
    : AbstractNote(t, encrypt(plainContent)) {                 // content lưu bản đã mã hóa
    passwordHash = std::hash<std::string>{}(password);         // không lưu mật khẩu gốc
}

bool EncryptedNote::checkPassword(const std::string& password) const {
    return std::hash<std::string>{}(password) == passwordHash;
}

std::string EncryptedNote::getDecryptedContent(const std::string& password) const {
    if (!checkPassword(password)) {
        return "";
    }
    return decrypt(content);
}

void EncryptedNote::display() const {
    std::cout << "Tieu de: " << title << std::endl;
    std::cout << "Noi dung: [DA MA HOA - nhap mat khau de xem]" << std::endl;
}
