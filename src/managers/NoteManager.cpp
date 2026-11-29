#include "NoteManager.h"
#include <algorithm>
#include <cctype>
#include <iostream>

Note::Note(int noteId,
           const std::string& noteTitle,
           const std::string& noteContent,
           const std::string& noteCategory,
           const std::vector<std::string>& noteTags)
    : id(noteId),
      title(noteTitle),
      content(noteContent),
      category(noteCategory.empty() ? "General" : noteCategory),
      tags(noteTags) {
}

int Note::getId() const {
    return id;
}

std::string Note::getTitle() const {
    return title;
}

std::string Note::getContent() const {
    return content;
}

std::string Note::getCategory() const {
    return category;
}

const std::vector<std::string>& Note::getTags() const {
    return tags;
}

void Note::setTitle(const std::string& newTitle) {
    title = newTitle;
}

void Note::setContent(const std::string& newContent) {
    content = newContent;
}

void Note::setCategory(const std::string& newCategory) {
    category = newCategory.empty() ? "General" : newCategory;
}

void Note::setTags(const std::vector<std::string>& newTags) {
    tags = newTags;
}

void Note::display() const {
    std::cout << "[ID: " << id << " | Danh muc: " << category << "]\n";
    std::cout << "  Tieu de : " << title << "\n";
    std::cout << "  Noi dung: " << content << "\n";
    std::cout << "  Tags    : ";
    if (tags.empty()) {
        std::cout << "(khong co)";
    } else {
        for (size_t i = 0; i < tags.size(); i++) {
            if (i > 0) {
                std::cout << ", ";
            }
            std::cout << "#" << tags[i];
        }
    }
    std::cout << "\n";
}

NoteManager::NoteManager() : nextId(1) {
}

NoteManager::~NoteManager() {
    clear();
}

void NoteManager::clear() {
    for (size_t i = 0; i < notes.size(); i++) {
        delete notes[i];
    }
    notes.clear();
    categoryMap.clear();
    nextId = 1;
}

std::string NoteManager::toLower(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

void NoteManager::addToCategoryMap(Note* note) {
    if (note != nullptr) {
        categoryMap[note->getCategory()].push_back(note);
    }
}

void NoteManager::removeFromCategoryMap(const std::string& category, Note* note) {
    auto it = categoryMap.find(category);
    if (it == categoryMap.end()) {
        return;
    }
    std::vector<Note*>& list = it->second;
    list.erase(std::remove(list.begin(), list.end(), note), list.end());
    if (list.empty()) {
        categoryMap.erase(it);
    }
}

bool NoteManager::addNote(int id,
                          const std::string& title,
                          const std::string& content,
                          const std::string& category,
                          const std::vector<std::string>& tags) {
    if (id <= 0) {
        std::cout << "Loi: ID phai la so nguyen duong (> 0).\n";
        return false;
    }
    if (findNoteById(id) != nullptr) {
        std::cout << "Loi: ID " << id << " da ton tai, khong the them!\n";
        return false;
    }

    Note* newNote = new Note(id, title, content, category, tags);
    notes.push_back(newNote);
    addToCategoryMap(newNote);

    if (id >= nextId) {
        nextId = id + 1;
    }
    return true;
}

int NoteManager::createNote(const std::string& title,
                            const std::string& content,
                            const std::string& category,
                            const std::vector<std::string>& tags) {
    while (findNoteById(nextId) != nullptr) {
        nextId++;
    }
    int assignedId = nextId;
    if (addNote(assignedId, title, content, category, tags)) {
        return assignedId;
    }
    return -1;
}

Note* NoteManager::findNoteById(int id) const {
    for (size_t i = 0; i < notes.size(); i++) {
        if (notes[i]->getId() == id) {
            return notes[i];
        }
    }
    return nullptr;
}

void NoteManager::showNotes() const {
    if (notes.empty()) {
        std::cout << "Danh sach ghi chu trong.\n";
        return;
    }
    for (size_t i = 0; i < notes.size(); i++) {
        notes[i]->display();
        std::cout << "\n";
    }
}

void NoteManager::showNotesByCategory(const std::string& category) const {
    std::string target = toLower(category);
    bool foundCategory = false;

    for (auto it = categoryMap.begin(); it != categoryMap.end(); ++it) {
        if (toLower(it->first) == target) {
            foundCategory = true;
            const std::vector<Note*>& list = it->second;
            std::cout << "=== Danh muc: " << it->first << " (" << list.size() << " ghi chu) ===\n";
            for (size_t i = 0; i < list.size(); i++) {
                list[i]->display();
                std::cout << "\n";
            }
        }
    }

    if (!foundCategory) {
        std::cout << "Khong co ghi chu nao thuoc danh muc '" << category << "'.\n";
    }
}

bool NoteManager::updateNote(int id,
                             const std::string& newTitle,
                             const std::string& newContent) {
    Note* target = findNoteById(id);
    if (target == nullptr) {
        std::cout << "Khong tim thay ghi chu co ID " << id << " de sua!\n";
        return false;
    }
    target->setTitle(newTitle);
    target->setContent(newContent);
    return true;
}

bool NoteManager::updateNote(int id,
                             const std::string& newTitle,
                             const std::string& newContent,
                             const std::string& newCategory,
                             const std::vector<std::string>& newTags) {
    Note* target = findNoteById(id);
    if (target == nullptr) {
        std::cout << "Khong tim thay ghi chu co ID " << id << " de sua!\n";
        return false;
    }

    std::string oldCategory = target->getCategory();
    target->setTitle(newTitle);
    target->setContent(newContent);
    target->setCategory(newCategory);
    target->setTags(newTags);

    if (oldCategory != target->getCategory()) {
        removeFromCategoryMap(oldCategory, target);
        addToCategoryMap(target);
    }
    return true;
}

bool NoteManager::deleteNote(int id) {
    for (size_t i = 0; i < notes.size(); i++) {
        if (notes[i]->getId() == id) {
            Note* target = notes[i];
            removeFromCategoryMap(target->getCategory(), target);
            notes.erase(notes.begin() + static_cast<std::ptrdiff_t>(i));
            delete target;
            std::cout << "Da xoa ghi chu ID " << id << ".\n";
            return true;
        }
    }
    std::cout << "Khong tim thay ghi chu co ID " << id << " de xoa!\n";
    return false;
}

void NoteManager::searchNote(const std::string& keyword) const {
    std::string key = toLower(keyword);
    if (key.empty()) {
        std::cout << "Tu khoa tim kiem khong duoc de trong.\n";
        return;
    }

    bool found = false;
    for (size_t i = 0; i < notes.size(); i++) {
        Note* note = notes[i];
        bool matchTitle = toLower(note->getTitle()).find(key) != std::string::npos;
        bool matchContent = toLower(note->getContent()).find(key) != std::string::npos;
        bool matchCategory = toLower(note->getCategory()).find(key) != std::string::npos;
        bool matchTag = false;
        const std::vector<std::string>& tags = note->getTags();
        for (size_t t = 0; t < tags.size(); t++) {
            if (toLower(tags[t]).find(key) != std::string::npos) {
                matchTag = true;
                break;
            }
        }

        if (matchTitle || matchContent || matchCategory || matchTag) {
            if (!found) {
                std::cout << "Ket qua tim kiem cho '" << keyword << "':\n";
            }
            note->display();
            std::cout << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Khong tim thay ghi chu nao phu hop voi '" << keyword << "'.\n";
    }
}

void NoteManager::searchByTag(const std::string& tag) const {
    std::string cleanTag = tag;
    if (!cleanTag.empty() && cleanTag[0] == '#') {
        cleanTag.erase(0, 1);
    }
    std::string key = toLower(cleanTag);
    if (key.empty()) {
        std::cout << "Tag tim kiem khong duoc de trong.\n";
        return;
    }

    bool found = false;
    for (size_t i = 0; i < notes.size(); i++) {
        const std::vector<std::string>& tags = notes[i]->getTags();
        for (size_t t = 0; t < tags.size(); t++) {
            if (toLower(tags[t]).find(key) != std::string::npos) {
                if (!found) {
                    std::cout << "Cac ghi chu co tag '" << cleanTag << "':\n";
                }
                notes[i]->display();
                std::cout << "\n";
                found = true;
                break;
            }
        }
    }

    if (!found) {
        std::cout << "Khong tim thay ghi chu nao co tag '" << cleanTag << "'.\n";
    }
}

const std::vector<Note*>& NoteManager::getAllNotes() const {
    return notes;
}

const std::map<std::string, std::vector<Note*>>& NoteManager::getCategoryMap() const {
    return categoryMap;
}
