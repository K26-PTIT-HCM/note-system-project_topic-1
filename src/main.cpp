#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include "ConsoleUI.h"
#include "NoteManager.h"
#include "TextNote.h"
#include "ChecklistNote.h"
#include "CodeNote.h"
#include "EncryptedNote.h"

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

                manager.addNote(
                    id,
                    make_unique<EncryptedNote>(title, content, password)
                );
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

        case 6:
            cout << "\n===== STATISTICS =====\n";
            cout << "Chuc nang thong ke can ket noi voi StatisticsService.\n";
            break;

        case 7:
            cout << "\n===== ENCRYPTED NOTES =====\n";
            cout << "Nhap ID ghi chu: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (manager.exists(id)) {
                cout << "Vui long su dung chuc nang xem ghi chu ma hoa.\n";
            } else {
                cout << "Khong tim thay ghi chu!\n";
            }
            break;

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
