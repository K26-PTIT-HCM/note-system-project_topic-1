#include "NoteManager.h"
#include <iostream>
#include <algorithm>
#include <cctype>

void NoteManager::addNote(int id, std::unique_ptr<AbstractNote> note) {
    if (note == nullptr || notes.find(id) != notes.end()) {
        std::cout << "ID da ton tai hoac ghi chu khong hop le!\n";
        return;
    }

    notes[id] = std::move(note);
    std::cout << "Them ghi chu thanh cong!\n";
}

void NoteManager::showNotes() const {
    if (notes.empty()) {
        std::cout << "Chua co ghi chu!\n";
        return;
    }

    for (const auto& item : notes) {
        std::cout << "\nID: " << item.first << "\n";
        item.second->display();
    }
}

void NoteManager::updateNote(int id, std::unique_ptr<AbstractNote> note) {
    auto it = notes.find(id);

    if (it == notes.end() || note == nullptr) {
        std::cout << "Khong tim thay ghi chu!\n";
        return;
    }

    it->second = std::move(note);
    std::cout << "Cap nhat ghi chu thanh cong!\n";
}

void NoteManager::deleteNote(int id) {
    if (notes.erase(id)) {
        std::cout << "Xoa ghi chu thanh cong!\n";
    } else {
        std::cout << "Khong tim thay ghi chu!\n";
    }
}

void NoteManager::searchNote(const std::string& keyword) const {
    std::string key = keyword;

    std::transform(key.begin(), key.end(), key.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

    bool found = false;

    for (const auto& item : notes) {
        std::string title = item.second->getTitle();

        std::transform(title.begin(), title.end(), title.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });

        if (title.find(key) != std::string::npos) {
            std::cout << "\nID: " << item.first << "\n";
            item.second->display();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Khong tim thay ghi chu!\n";
    }
}

bool NoteManager::exists(int id) const {
    return notes.find(id) != notes.end();
}

std::vector<const AbstractNote*> NoteManager::getAllNotes() const {
    std::vector<const AbstractNote*> result;
    for (const auto& item : notes) {
        result.push_back(item.second.get());
    }
    return result;
}

AbstractNote* NoteManager::getNote(int id) const {
    auto it = notes.find(id);
    if (it == notes.end()) return nullptr;
    return it->second.get();
}
