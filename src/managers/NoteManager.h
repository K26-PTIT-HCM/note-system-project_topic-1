#ifndef NOTE_MANAGER_H
#define NOTE_MANAGER_H

#include <map>
#include <string>
#include <vector>

class Note {
private:
    int id;
    std::string title;
    std::string content;
    std::string category;
    std::vector<std::string> tags;

public:
    Note(int noteId,
         const std::string& noteTitle,
         const std::string& noteContent,
         const std::string& noteCategory = "General",
         const std::vector<std::string>& noteTags = {});

    int getId() const;
    std::string getTitle() const;
    std::string getContent() const;
    std::string getCategory() const;
    const std::vector<std::string>& getTags() const;

    void setTitle(const std::string& newTitle);
    void setContent(const std::string& newContent);
    void setCategory(const std::string& newCategory);
    void setTags(const std::vector<std::string>& newTags);

    void display() const;
};

class NoteManager {
private:
    std::vector<Note*> notes;
    std::map<std::string, std::vector<Note*>> categoryMap;
    int nextId;

    void addToCategoryMap(Note* note);
    void removeFromCategoryMap(const std::string& category, Note* note);
    static std::string toLower(const std::string& text);

public:
    NoteManager();
    ~NoteManager();

    NoteManager(const NoteManager&) = delete;
    NoteManager& operator=(const NoteManager&) = delete;

    bool addNote(int id,
                 const std::string& title,
                 const std::string& content,
                 const std::string& category = "General",
                 const std::vector<std::string>& tags = {});
    int createNote(const std::string& title,
                   const std::string& content,
                   const std::string& category = "General",
                   const std::vector<std::string>& tags = {});

    Note* findNoteById(int id) const;
    void showNotes() const;
    void showNotesByCategory(const std::string& category) const;

    bool updateNote(int id,
                    const std::string& newTitle,
                    const std::string& newContent);
    bool updateNote(int id,
                    const std::string& newTitle,
                    const std::string& newContent,
                    const std::string& newCategory,
                    const std::vector<std::string>& newTags);

    bool deleteNote(int id);
    void clear();

    void searchNote(const std::string& keyword) const;
    void searchByTag(const std::string& tag) const;

    const std::vector<Note*>& getAllNotes() const;
    const std::map<std::string, std::vector<Note*>>& getCategoryMap() const;
};

#endif
