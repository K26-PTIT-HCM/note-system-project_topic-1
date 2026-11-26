#ifndef CodeNote_h
#define CodeNote_h

#include "AbstractNote.h"
#include <string>
using namespace std;

class CodeNote : public AbstractNote {
    private:
    string Language;

    public:
    CodeNote (string t, string c, string lang);
     
    void setCode (const string &newCode);
    void setLanguage (const string &newLanguage);

    string getLanguage () const;

    void display () const override;

};
#endif