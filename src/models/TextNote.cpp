#include <iostream>
#include "AbstractNote.h"
#include "TextNote.h"
using namespace std;
int main() {
    TextNote note("Hoc C++", "tim hieu lap trinh huong doi tuong");
    cout <<"==== QUANLY GHI CHU ====" << endl;
    note.display();
    cout <<
    "===========================" << endl;
    return 0;
}
