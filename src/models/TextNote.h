#include "TextNote.h"
TextNote::TextNote(string t, string c)
: AbstractNote(t,c) {
}
void TextNote::display() const {
    cout <<"Tieu de:" << title <<
    endl;
    cout << "noi dung:" << content <<
    endl;
}
