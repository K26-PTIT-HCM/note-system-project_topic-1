#ifndef ENCRYPTEDNOTE_H
#define ENCRYPTEDNOTE_H

#include <string>
#include "AbstractNote.h"

// Ghi chu duoc ma hoa: noi dung luu o dang ma hoa, chi xem duoc khi nhap dung mat khau.
class EncryptedNote : public AbstractNote {
private:
    size_t passwordHash;                       // Encapsulation: bên ngoài không đọc/sửa trực tiếp
    static const int SHIFT = 3;                // khóa dịch của mã Caesar

    static std::string encrypt(const std::string& text);
    static std::string decrypt(const std::string& text);

public:
    EncryptedNote(std::string t, std::string plainContent, std::string password);

    bool checkPassword(const std::string& password) const;
    std::string getDecryptedContent(const std::string& password) const;  // rỗng nếu sai mật khẩu

    void display() const override;             // Polymorphism: không để lộ nội dung
};

#endif
