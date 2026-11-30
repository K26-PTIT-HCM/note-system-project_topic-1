#include "AbstractNote.h"

AbstractNote::AbstractNote(string t, string c) {
    title = t;
    content = c;
}

string AbstractNote::getTitle() const {
    return title;
}

AbstractNote::~AbstractNote() {
}
