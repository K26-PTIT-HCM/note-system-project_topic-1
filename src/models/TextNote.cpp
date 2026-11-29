#include "TextNote.h"
#include <iostream>

TextNote::TextNote(string t, string c)
    : AbstractNote(t, c) {
}

void TextNote::display() const {
    cout << "Tieu de: " << title << endl;
    cout << "Noi dung: " << content << endl;
}
