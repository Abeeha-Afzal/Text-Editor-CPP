#ifndef UNDO_H
#define UNDO_H

#include <string>
#include "Document.h"
using namespace std;

struct UndoAction {
    string type; // Which type of operation :insert,replace etc..
    int line;  
    int pos;
    string oldText; //if we do replace or delete
    string newText; // if we do insert or replace 
    int batchId; // if we do replace all, so we use batch id 1,2,3, depends how many time we do replace 
                  //and for single operation it uses 0.
};

struct StackNode {
    UndoAction data;
    StackNode* next;
};

class UndoStack {
private:
    StackNode* top;
public:
    UndoStack();
    ~UndoStack();
    
    bool isEmpty() const;
    void clear();
    void push(const UndoAction& action);
    UndoAction pop();
    void undo(Document& doc); //main function of undo as it reverses 
    void showHistory() const; // displays all stored actions
};

#endif
