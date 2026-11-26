#ifndef ChecklistNote_h
#define ChecklistNote_h

#include "AbstractNote.h"
#include <string>
#include <vector>
#include <cstddef>

using namespace std;

class ChecklistNote : public AbstractNote {
    private:
    struct ChecklistItem {
        string task;
        bool completed = false;

    };
    vector <ChecklistItem> items;
public:
 ChecklistNote (string t, string c);
 void addItem (const string &newItem);
 void markCompleted(size_t index);
 void display () const override;
};
#endif
