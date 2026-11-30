#ifndef TEXTNOTE_H
#define TEXTNOTE_H

#include "AbstractNote.h"

class TextNote : public AbstractNote {
public:
    TextNote(string t, string c);

    void display() const override;
};

#endif
