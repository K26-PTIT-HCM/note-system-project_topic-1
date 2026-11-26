#include "CodeNote.h"
#include <iostream>
using namespace std;

CodeNote :: CodeNote(string t,string c, string lang)
 : AbstractNote(t,c) {
    language = lang;
 }

 void CodeNote :: setCode(const string &newCode) {
    content = newCode;
 }

 void CodeNote :: setLanguage(const string &newLanguage) {
    language = newLanguage;
 }
 string CodeNote :: getLanguage ()const {
    return language;
 }

 void CodeNote :: display () const {
    cout << "----- CODE NOTE -----" << endl;
    cout << "Tieu de: " << title << endl;
    cout << "Ngon ngu: " << language << endl;
    cout << "Noi dung code: " << endl;
    cout << content << endl;
 }