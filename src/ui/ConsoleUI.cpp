#include <iostream>
#include "ConsoleUI.h"

using namespace std;

void ConsoleUI::showMenu() {
    cout << "\n===== NOTE SYSTEM =====\n";
    cout << "1. Create Note\n";
    cout << "2. View All Notes\n";
    cout << "3. Search Note\n";
    cout << "4. Update Note\n";
    cout << "5. Delete Note\n";
    cout << "6. View Statistics\n";
    cout << "7. Encrypted Notes\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}
