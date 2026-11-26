#include "ChecklistNote.h"
#include <iostream>
using namespace std;

ChecklistNote :: ChecklistNote(string t, string c)
 :AbstractNote(t,c) {
 }

 void ChecklistNote :: addItem (const string &newItem){
    ChecklistItem item;

    item.task = newItem;
    item.completed = false;

    items.push_back(item);
 }

 void ChecklistNote :: markCompleted(size_t index) {
    if (index < items.size()){
     items [index].completed = true;
    }
 }

 void ChecklistNote :: display () const {
    cout << "----- CHECKLIST NOTE -----" << endl;
    cout << "Tieu de: " << title << endl;
    cout << "Noi dung: "<< content << endl;

    cout << "Danh sach cong viec: " << endl;

    for(size_t i=0; i < items.size(); i++){
        cout << i+1 << ". ";
        if (items[i].completed) {
            cout << "[x] " ;
        }
        else {
            cout << "[ ] ";
        }
        cout << items[i].task << endl;
    }
 }