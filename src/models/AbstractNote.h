#ifndef ABSTRACTNOTE_H
#define ABSTRACTNOTE_H

#include <iostream>
#include <string>
using namespace std;

class AbstractNote {
protected:
    string title;
    string content;

public:
    AbstractNote(string t, string c);

    virtual void display() const = 0;

    virtual std::string toCSV() const { return title + "," + content; }

    string getTitle() const;
    string getContent() const;

    virtual ~AbstractNote();
};

#endif
