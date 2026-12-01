#include "EncryptedNote.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

namespace {
constexpr std::uint64_t kFnvOffsetBasis = 1469598103934665603ULL;
constexpr std::uint64_t kFnvPrime = 1099511628211ULL;
constexpr int kStretchRounds = 1000;  // làm chậm việc dò mật khẩu (học tập)
}

// ---------------------------------------------------------------------------
// Hàm băm và tiện ích nội bộ
// ---------------------------------------------------------------------------

std::uint64_t EncryptedNote::fnv1a64(const std::string& data, std::uint64_t seed) {
    std::uint64_t h = seed;
    for (unsigned char c : data) {
        h ^= c;
        h *= kFnvPrime;
    }
    return h;
}

std::string EncryptedNote::u64ToHex(std::uint64_t value) {
    std::ostringstream oss;
    oss << std::hex << std::setw(16) << std::setfill('0') << value;
    return oss.str();
}

std::string EncryptedNote::bytesToHex(const std::string& bytes) {
    static const char digits[] = "0123456789abcdef";
    std::string out;
    out.reserve(bytes.size() * 2);
    for (unsigned char c : bytes) {
        out.push_back(digits[c >> 4]);
        out.push_back(digits[c & 0x0F]);
    }
    return out;
}

std::optional<std::string> EncryptedNote::hexToBytes(const std::string& hex) {
    if (hex.size() % 2 != 0) return std::nullopt;
    std::string out;
    out.reserve(hex.size() / 2);
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        int hi = 0, lo = 0;
        for (int k = 0; k < 2; ++k) {
            char ch = hex[i + k];
            int v;
            if (ch >= '0' && ch <= '9') v = ch - '0';
            else if (ch >= 'a' && ch <= 'f') v = ch - 'a' + 10;
            else if (ch >= 'A' && ch <= 'F') v = ch - 'A' + 10;
            else return std::nullopt;
            if (k == 0) hi = v; else lo = v;
        }
        out.push_back(static_cast<char>((hi << 4) | lo));
    }
    return out;
}

std::string EncryptedNote::randomSalt() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<std::uint64_t> dist;
    return u64ToHex(dist(gen)) + u64ToHex(dist(gen));  // 32 ký tự hex
}

// Khóa = salt + '|' + mật khẩu. Cùng mật khẩu nhưng khác salt => khác khóa.
std::string EncryptedNote::encryptionKey(const std::string& salt, const std::string& password) {
    return salt + "|" + password;
}

// Băm lặp nhiều vòng: mỗi vòng phụ thuộc kết quả vòng trước.
std::string EncryptedNote::computePasswordHash(const std::string& salt, const std::string& password) {
    const std::string key = encryptionKey(salt, password);
    std::uint64_t h = fnv1a64(key, kFnvOffsetBasis);
    for (int i = 0; i < kStretchRounds; ++i) {
        h = fnv1a64(std::to_string(h) + key, h);
    }
    return u64ToHex(h);
}

// Keystream: cứ mỗi 8 byte dữ liệu thì sinh một khối 64-bit mới từ (khóa, chỉ số khối).
// Phép XOR có tính đối xứng: áp dụng 2 lần với cùng khóa sẽ ra lại dữ liệu gốc.
std::string EncryptedNote::xorWithKeystream(const std::string& data, const std::string& key) {
    std::string out(data.size(), '\0');
    std::uint64_t block = 0;
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (i % 8 == 0) {
            block = fnv1a64(key + "#" + std::to_string(i / 8), kFnvOffsetBasis);
        }
        unsigned char ks = static_cast<unsigned char>((block >> (8 * (i % 8))) & 0xFF);
        out[i] = static_cast<char>(static_cast<unsigned char>(data[i]) ^ ks);
    }
    return out;
}

// ---------------------------------------------------------------------------
// Kiểm tra mật khẩu
// ---------------------------------------------------------------------------

std::string EncryptedNote::checkPasswordStrength(const std::string& password) {
    if (password.size() < kMinPasswordLength) {
        return "Mật khẩu phải có ít nhất " + std::to_string(kMinPasswordLength) + " ký tự.";
    }
    bool hasLetter = false, hasDigit = false;
    for (unsigned char c : password) {
        if (std::isalpha(c)) hasLetter = true;
        if (std::isdigit(c)) hasDigit = true;
        if (std::isspace(c)) return "Mật khẩu không được chứa khoảng trắng.";
    }
    if (!hasLetter || !hasDigit) {
        return "Mật khẩu phải có cả chữ cái và chữ số.";
    }
    return "";
}

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------

EncryptedNote::EncryptedNote(const std::string& title,
                             const std::string& plainText,
                             const std::string& password)
    : AbstractNote(title, "") {
    const std::string reason = checkPasswordStrength(password);
    if (!reason.empty()) {
        throw std::invalid_argument(reason);
    }
    salt = randomSalt();
    passwordHash = computePasswordHash(salt, password);
    content = bytesToHex(xorWithKeystream(plainText, encryptionKey(salt, password)));
}

EncryptedNote::EncryptedNote(const std::string& title,
                             const std::string& storedSalt,
                             const std::string& storedPasswordHash,
                             const std::string& cipherHex)
    : AbstractNote(title, cipherHex), salt(storedSalt), passwordHash(storedPasswordHash) {
    if (!hexToBytes(cipherHex).has_value()) {
        throw std::invalid_argument("Dữ liệu mã hóa không hợp lệ (không phải hex).");
    }
}

// ---------------------------------------------------------------------------
// Chức năng công khai
// ---------------------------------------------------------------------------

bool EncryptedNote::verifyPassword(const std::string& password) const {
    return computePasswordHash(salt, password) == passwordHash;
}

std::optional<std::string> EncryptedNote::decrypt(const std::string& password) const {
    if (!verifyPassword(password)) {
        return std::nullopt;
    }
    std::optional<std::string> cipher = hexToBytes(content);
    if (!cipher.has_value()) {
        return std::nullopt;
    }
    return xorWithKeystream(*cipher, encryptionKey(salt, password));
}

bool EncryptedNote::changePassword(const std::string& oldPassword, const std::string& newPassword) {
    if (!checkPasswordStrength(newPassword).empty()) {
        return false;
    }
    std::optional<std::string> plain = decrypt(oldPassword);
    if (!plain.has_value()) {
        return false;
    }
    // Tạo salt mới để khóa cũ không còn dùng được cho bản mã mới.
    salt = randomSalt();
    passwordHash = computePasswordHash(salt, newPassword);
    content = bytesToHex(xorWithKeystream(*plain, encryptionKey(salt, newPassword)));
    return true;
}

void EncryptedNote::display() const {
    std::cout << "[MÃ HÓA] " << getTitle() << " (nội dung đã được ẩn, cần mật khẩu để xem)\n";
}

std::string EncryptedNote::toCSV() const {
    return getTitle() + "," + salt + "," + passwordHash + "," + content;
}
