#ifndef NOTE_MANAGER_H
#define NOTE_MANAGER_H

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "AbstractNote.h"

class NoteManager {
private:
    std::map<int, std::unique_ptr<AbstractNote>> notes;

public:
    void addNote(int id, std::unique_ptr<AbstractNote> note);
    void showNotes() const;
    void updateNote(int id, std::unique_ptr<AbstractNote> note);
    void deleteNote(int id);
    void searchNote(const std::string& keyword) const;
    bool exists(int id) const;
    std::vector<const AbstractNote*> getAllNotes() const;
    AbstractNote* getNote(int id) const;
};

#endif
