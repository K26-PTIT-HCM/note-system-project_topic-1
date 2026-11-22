#ifndef NOTE_MANAGER_H
#define NOTE_MANAGER_H

#include <string>
#include <map>

struct Note {
    std::string title;
    std::string content;
};

void addNote(std::map<int, Note>& notes, int id, std::string title, std::string content);
void showNotes(const std::map<int, Note>& notes);
void updateNote(std::map<int, Note>& notes, int id, std::string title, std::string content);
void deleteNote(std::map<int, Note>& notes, int id);
void searchNote(const std::map<int, Note>& notes, std::string keyword);

#endif