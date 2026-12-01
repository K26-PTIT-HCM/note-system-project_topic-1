#include "AbstractNote.h"

AbstractNote::AbstractNote(string t, string c) {
    title = t;
    content = c;
}

string AbstractNote::getTitle() const {
    return title;
}

string AbstractNote::getContent() const {
    return content;
}

AbstractNote::~AbstractNote() {
}
