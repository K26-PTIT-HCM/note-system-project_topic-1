# PROJECT 1 — NOTE SYSTEM (C++) 
**Thành viên:** Khánh Huyền


## Mục lục

1. [Nhiệm vụ cá nhân](#1-nhiệm-vụ-cá-nhân)
2. [Tổng kết kiến thức C++ và OOP](#2-tổng-kết-kiến-thức-c-và-oop)
3. [Phân tích nhiệm vụ của Huyền](#3-phân-tích-nhiệm-vụ-của-huyền)
4. [Các bước thực hiện ChecklistNote](#4-các-bước-thực-hiện-checklistnote)
5. [Các bước thực hiện CodeNote](#5-các-bước-thực-hiện-codenote)


---

## 1. Nhiệm vụ cá nhân


| Mục | Mục đích | Kết quả|
|---|---|---|
| `Cú pháp C++` và `OPP`| Nắm được kiến thức lõi C++ | File Readme note code đã học kèm ví dụ đã check |
| `ChecklistNote` | Tạo danh sách công việc có thể tích chọn hoàn thành. | “[ ] Học C++” - trước khi hoàn thành;  “[x] Học C++” - sau khi hoàn thành|
| `CodeNote` | Lưu đoạn mã nguồn và tên ngôn ngữ | có thể ghi chú chứa đoạn code mà người dùng có thể lưu, xem lại và chỉnh sửa. |


### Cấu trúc thư mục liên quan

```text
NoteSystem/
├── README.md
└── src/
    ├── main.cpp
    ├── models/
    │   ├── AbstractNote.h       # Thành viên khác phụ trách
    │   ├── AbstractNote.cpp
    │   ├── TextNote.h
    │   ├── TextNote.cpp
    │   ├── ChecklistNote.h      # Huyền
    │   ├── ChecklistNote.cpp    # Huyền
    │   ├── CodeNote.h           # Huyền
    │   └── CodeNote.cpp         # Huyền
    ├── managers/
    ├── services/
    └── ui/
```

> Sơ đồ chỉ minh họa kết quả mình làm đang hiển thị trong mục nào của nhóm

---

## 2. Tổng kết kiến thức C++ và OOP

### 2.1. Cú pháp cơ bản của C++
#### 2.1.1. Chuỗi, if-else, lặp for

```cpp
#include <iostream>  // Thư viện để in ra màn hình
#include <string>    // Kiểu dữ liệu std::string

int main() {
    std::string noteTitle = "Hoc C++";  // Khai báo biến
    int totalItems = 3;
    bool completed = false;

    if (!completed) {                     // Câu lệnh điều kiện
        std::cout << noteTitle << ": " << totalItems << " viec\n";
    }

    return 0;
}
```

#### 2.1.2. `std::vector` — danh sách có thể thay đổi kích thước

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> tasks = {"Viet code", "Test", "Tao PR"};
    tasks.push_back("Review");

    for (std::size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i] << '\n';
    }
    return 0;
}
```

**Ứng dụng:** `ChecklistNote` cần `std::vector<ChecklistItem>` để lưu nhiều công việc; mỗi `ChecklistItem` ghi nhận nội dung và trạng thái đã làm/chưa làm.

#### 2.1.3. Class, thuộc tính, phương thức và đóng gói

```cpp
class ChecklistItem { 
private: //che giấu dữ liệu bên trong - đóng gói 
    std::string text_;    // Không cho bên ngoài sửa trực tiếp
    bool completed_;

public:    // giao diện cho các đối tượng khác sử dụng
    explicit ChecklistItem(const std::string& text)
        : text_(text), completed_(false) {}

    bool isCompleted() const { return completed_; }
    void setCompleted(bool value) { completed_ = value; }
};
```


## 3. Phân tích nhiệm vụ của Huyền

### 3.1. ChecklistNote là gì?

`ChecklistNote` là ghi chú dạng **danh sách công việc**, mỗi công việc có:

- **Nội dung**: ví dụ `"Hoan thanh ChecklistNote"`.
- **Trạng thái**: `false` (chưa hoàn thành) hoặc `true` (đã hoàn thành).

Chức năng nên có: thêm công việc, đánh dấu/bỏ đánh dấu, xóa công việc, xem danh sách, đếm số việc hoàn thành.

Ví dụ trên console:

```text
=== Checklist: Viec can lam Project 1 ===
[x] 1. Hoc ke thua
[ ] 2. Viet ChecklistNote
[ ] 3. Viet CodeNote
Hoan thanh: 1/3
```

### 3.2. CodeNote là gì?

`CodeNote` là ghi chú chứa **đoạn mã nguồn**, thường có:

- **Tiêu đề**: ví dụ `"Vi du OOP"`.
- **Ngôn ngữ**: `"C++"`, `"Python"`…
- **Nội dung code**: chuỗi có thể gồm nhiều dòng.

Chức năng nên có: tạo ghi chú code, xem mã nguồn, thay nội dung code, sửa tên ngôn ngữ.

Ví dụ trên console:

```text
=== CodeNote: Vi du OOP ===
Ngon ngu: C++
class Student {
public:
    void study() {}
};
```
## 4. Các bước thực hiện ChecklistNote

1. Tạo 2 file: `ChecklistNote.h` và `ChecklistNote.cpp`.
2. Xây dựng class `ChecklistNote` kế thừa `AbstractNote`.
3. Sử dụng `vector` để lưu danh sách công việc.
4. Viết các chức năng: thêm, xóa, đánh dấu hoàn thành công việc.
5. Viết hàm `display()` để hiển thị checklist.
6. Kiểm tra và xử lý lỗi.
 
## 5. Các bước thực hiện CodeNote

1. Tạo 2 file: `CodeNote.h` và `CodeNote.cpp`.
2. Xây dựng class `CodeNote` kế thừa `AbstractNote`.
3. Khai báo thuộc tính lưu ngôn ngữ lập trình và đoạn code.
4. Viết các hàm lấy và cập nhật dữ liệu (`getter/setter`).
5. Viết hàm `display()` để hiển thị đoạn code.
6. Kiểm tra và xử lý lỗi.
