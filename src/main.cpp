#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "ConsoleUI.h"
#include "NoteManager.h"
#include "TextNote.h"
#include "ChecklistNote.h"
#include "CodeNote.h"
#include "EncryptedNote.h"
#include "StatisticsService.h"

using namespace std;

int main() {
    NoteManager manager;
    ConsoleUI ui;

    int choice;
    int id;

    string title;
    string content;
    string keyword;

    do {
        ui.showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Lua chon khong hop le!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

        case 1: {
            cout << "\n===== CREATE NOTE =====\n";
            cout << "1. Text Note\n";
            cout << "2. Checklist Note\n";
            cout << "3. Code Note\n";
            cout << "4. Encrypted Note\n";
            cout << "Chon loai ghi chu: ";

            int type;
            cin >> type;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nhap ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (manager.exists(id)) {
                cout << "ID da ton tai!\n";
                break;
            }

            cout << "Nhap tieu de: ";
            getline(cin, title);

            cout << "Nhap noi dung: ";
            getline(cin, content);

            switch (type) {
            case 1:
                manager.addNote(
                    id,
                    make_unique<TextNote>(title, content)
                );
                break;

            case 2: {
                auto note = make_unique<ChecklistNote>(title, content);

                int n;
                cout << "Nhap so cong viec: ";
                cin >> n;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                for (int i = 0; i < n; i++) {
                    string task;
                    cout << "Cong viec " << i + 1 << ": ";
                    getline(cin, task);
                    note->addItem(task);
                }

                manager.addNote(id, move(note));
                break;
            }

            case 3: {
                string language;
                cout << "Nhap ngon ngu lap trinh: ";
                getline(cin, language);

                manager.addNote(
                    id,
                    make_unique<CodeNote>(title, content, language)
                );
                break;
            }

            case 4: {
                string password;
                cout << "Nhap mat khau: ";
                getline(cin, password);

                try {
                    manager.addNote(
                        id,
                        make_unique<EncryptedNote>(title, content, password)
                    );
                } catch (const std::invalid_argument& e) {
                    cout << e.what() << "\n";
                }
                break;
            }

            default:
                cout << "Loai ghi chu khong hop le!\n";
                break;
            }

            break;
        }

        case 2:
            cout << "\n===== ALL NOTES =====\n";
            manager.showNotes();
            break;

        case 3:
            cout << "Nhap tu khoa can tim: ";
            getline(cin, keyword);
            manager.searchNote(keyword);
            break;

        case 4: {
            cout << "Nhap ID can cap nhat: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!manager.exists(id)) {
                cout << "Khong tim thay ghi chu!\n";
                break;
            }

            cout << "Nhap tieu de moi: ";
            getline(cin, title);

            cout << "Nhap noi dung moi: ";
            getline(cin, content);

            manager.updateNote(
                id,
                make_unique<TextNote>(title, content)
            );

            break;
        }

        case 5:
            cout << "Nhap ID can xoa: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            manager.deleteNote(id);
            break;

        case 6: {
            cout << "\n===== STATISTICS =====\n";
            StatisticsService statsService;
            NoteStatistics s = statsService.analyze(manager.getAllNotes());

            cout << "Tong so ghi chu: " << s.totalNotes << "\n";
            cout << "Ghi chu thuong: " << s.plainNotes << "\n";
            cout << "Ghi chu ma hoa: " << s.encryptedNotes << "\n";
            cout << "Tong so tu: " << s.totalWords << "\n";
            cout << "Trung binh tu/ghi chu: " << s.averageWords << "\n";
            cout << "Tu xuat hien nhieu nhat: "
                 << (s.mostFrequentWord.empty() ? "(khong co)" : s.mostFrequentWord) << "\n";
            break;
        }

        case 7: {
            cout << "\n===== ENCRYPTED NOTES =====\n";
            cout << "Nhap ID ghi chu: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            AbstractNote* base = manager.getNote(id);
            if (base == nullptr) {
                cout << "Khong tim thay ghi chu!\n";
                break;
            }

            EncryptedNote* enc = dynamic_cast<EncryptedNote*>(base);
            if (enc == nullptr) {
                cout << "Ghi chu nay khong phai ghi chu ma hoa!\n";
                break;
            }

            cout << "1. Xem noi dung\n";
            cout << "2. Doi mat khau\n";
            cout << "Chon: ";
            int sub;
            cin >> sub;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string password;
            cout << "Nhap mat khau: ";
            getline(cin, password);

            if (sub == 1) {
                auto plain = enc->decrypt(password);
                if (plain.has_value()) {
                    cout << "Tieu de: " << enc->getTitle() << "\n";
                    cout << "Noi dung: " << *plain << "\n";
                } else {
                    cout << "Sai mat khau!\n";
                }
            } else if (sub == 2) {
                string newPassword;
                cout << "Nhap mat khau moi: ";
                getline(cin, newPassword);

                string reason = EncryptedNote::checkPasswordStrength(newPassword);
                if (!reason.empty()) {
                    cout << reason << "\n";
                    break;
                }

                if (enc->changePassword(password, newPassword)) {
                    cout << "Doi mat khau thanh cong!\n";
                } else {
                    cout << "Mat khau cu khong dung!\n";
                }
            } else {
                cout << "Lua chon khong hop le!\n";
            }
            break;
        }

        case 0:
            cout << "Cam on ban da su dung Note System!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
            break;
        }

    } while (choice != 0);

    return 0;
}
