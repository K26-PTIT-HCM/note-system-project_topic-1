#ifndef ENCRYPTEDNOTE_H
#define ENCRYPTEDNOTE_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include "AbstractNote.h"

// Ghi chú được mã hóa bằng mật khẩu.
//
// Lưu ý quan trọng: thuật toán trong file này chỉ phục vụ mục đích HỌC TẬP
// (XOR với keystream sinh từ hash). Nó KHÔNG đủ an toàn cho dữ liệu thật.
// Dự án thực tế sẽ dùng thư viện mật mã chuẩn (OpenSSL, libsodium...).
//
// Nội dung đã mã hóa được lưu dưới dạng chuỗi hex để không chứa dấu ','
// hoặc ký tự xuống dòng, tránh làm hỏng file CSV.
class EncryptedNote : public AbstractNote {
public:
    static constexpr std::size_t kMinPasswordLength = 6;

private:
    std::string salt;          // chuỗi ngẫu nhiên riêng cho từng ghi chú (hex)
    std::string passwordHash;  // hash của (salt + mật khẩu). KHÔNG lưu mật khẩu gốc.
    // "content" (kế thừa từ AbstractNote) giữ bản mã dạng hex.

    static std::string encryptionKey(const std::string& salt, const std::string& password);
    static std::string computePasswordHash(const std::string& salt, const std::string& password);
    static std::string xorWithKeystream(const std::string& data, const std::string& key);
    static std::uint64_t fnv1a64(const std::string& data, std::uint64_t seed);
    static std::string u64ToHex(std::uint64_t value);
    static std::string bytesToHex(const std::string& bytes);
    static std::optional<std::string> hexToBytes(const std::string& hex);
    static std::string randomSalt();

public:
    // Tạo ghi chú mới từ nội dung gốc. Ném std::invalid_argument nếu mật khẩu yếu.
    EncryptedNote(const std::string& title,
                  const std::string& plainText,
                  const std::string& password);

    // Khôi phục ghi chú đã lưu (dùng khi đọc từ file).
    // Ném std::invalid_argument nếu cipherHex không hợp lệ.
    EncryptedNote(const std::string& title,
                  const std::string& storedSalt,
                  const std::string& storedPasswordHash,
                  const std::string& cipherHex);

    // Kiểm tra mật khẩu có đúng không (không giải mã).
    bool verifyPassword(const std::string& password) const;

    // Giải mã nội dung. Trả về std::nullopt nếu sai mật khẩu.
    std::optional<std::string> decrypt(const std::string& password) const;

    // Đổi mật khẩu. Trả về false nếu mật khẩu cũ sai hoặc mật khẩu mới yếu.
    bool changePassword(const std::string& oldPassword, const std::string& newPassword);

    // Trả về chuỗi rỗng nếu mật khẩu hợp lệ, ngược lại trả về lý do.
    static std::string checkPasswordStrength(const std::string& password);

    // Hiển thị tiêu đề, nội dung luôn được ẩn.
    void display() const override;

    // Định dạng CSV: title,salt,passwordHash,cipherHex
    std::string toCSV() const override;

    const std::string& getSalt() const { return salt; }
    const std::string& getPasswordHash() const { return passwordHash; }
};

#endif
