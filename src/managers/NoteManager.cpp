#include "NoteManager.h"
#include <iostream>
#include <cctype>

std::string toLower(std::string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void addNote(std::map<int, Note>& notes, int id, std::string title, std::string content) {
    notes[id] = {title, content};
}

void showNotes(const std::map<int, Note>& notes) {
    for (auto item : notes) {
        std::cout << item.first << " - " << item.second.title << " - " << item.second.content << "\n";
    }
}

void updateNote(std::map<int, Note>& notes, int id, std::string title, std::string content) {
    notes[id] = {title, content};
}

void deleteNote(std::map<int, Note>& notes, int id) {
    notes.erase(id);
}

void searchNote(const std::map<int, Note>& notes, std::string keyword) {
    keyword = toLower(keyword);
    for (auto item : notes) {
        if (toLower(item.second.title).find(keyword) != std::string::npos) {
            std::cout << "Tim thay: " << item.first << " - " << item.second.title << "\n";
        }
    }
}