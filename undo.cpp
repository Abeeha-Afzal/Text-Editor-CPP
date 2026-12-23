#include "undo.h"
#include <iostream>

using namespace std;

UndoStack::UndoStack() : top(nullptr) {}
UndoStack::~UndoStack() { clear(); }
bool UndoStack::isEmpty() const { return top == nullptr; }

void UndoStack::clear()  //it clears all the undo action =stack empty 
{
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

void UndoStack::push(const UndoAction& action) 
// saves a new editing action (line,pos and all)
{
    StackNode* node = new StackNode();
    node->data = action; // We r doing diff action like pos,line etcc
    node->next = top;
    top = node;
}

UndoAction UndoStack::pop() 
//
{
    UndoAction empty = {"NONE", 0, 0, "", "", 0};
    if (isEmpty()) return empty;
    StackNode* temp = top;
    UndoAction action = temp->data; // copy data into action variable 
    top = top->next;
    delete temp;
    return action; // return it to undo function 
}
// reverses the action into document
void UndoStack::undo(Document& doc) {
    if (isEmpty()) {
        cout << "Nothing to undo!\n";
        return;
    }
    UndoAction action = pop(); // latest one ,recent one 
    const int batch = action.batchId; // note batch id 
    bool match = true;
    do {
        if (action.type == "INSERT")
        {  // reverse cuz if the txt inserted , Undo must delete it from the document.

            match = doc.deleteText(action.line, action.pos, static_cast<int>(action.newText.length()));
        } // Convert string length to int so deleteText knows how many characters to remove.

        else if (action.type == "DELETE")
         {
            match = doc.insertText(action.line, action.pos, action.oldText);
        } 
        else if (action.type == "REPLACE") 
        {
            if (!action.newText.empty()) //CHECK IF OUR NEW TXT != ""
            match = doc.deleteText(action.line, action.pos, static_cast<int>(action.newText.length()));
          // AS we are performing undo ,remove the new text and rewrite the previous text.
            if (match && !action.oldText.empty())
             match = doc.insertText(action.line, action.pos, action.oldText);
        } 
        else if (action.type == "INSERT_LINE")
         {
            match = doc.deleteLine(action.line);
        } 
        else if (action.type == "DELETE_LINE") 
        {
            match = doc.insertLine(action.line, action.oldText);
        } 
        else {
            match = false;// If no matching operation is found.
        }
        if (batch > 0 && !isEmpty() && top->data.batchId == batch) 
        action = pop();// condition fOR replace all 

        else break;

    } while (true);
    cout << (match ? "Undo successful!\n" : "Undo could not be completed.\n");
}

void UndoStack::showHistory() const {
    if (isEmpty()) {
        cout << "Undo history is empty.\n";
        return;
    }

    const StackNode* current = top;
    int number = 1;
    cout << "Recent action first:\n";
    while (current != nullptr) 
    {
        cout << number++ << "- " << current->data.type << " (line " << current->data.line << ", position " << current->data.pos << ")\n";
        current = current->next;
    }
}
