#ifndef SEARCHREPLACE_H
#define SEARCHREPLACE_H

#include <string>
#include "Document.h"
#include "undo.h"
using namespace std;

struct MatchLocation {
    int line;
    int pos;
};

class ResultArray //dynamic array
{ 
private:
    MatchLocation* data;
    int capacity; //for array capacity( physical size)
    int count; // Keep track of how many slots are used(logical size)
    void resize(); //for resizing the array when it gets full

public:
    ResultArray();
    ~ResultArray();
    void add(int line, int pos);// Store the location of a newly found one
    void clear();   // resets count to 0 for a fresh search otherwise it will merge to previous one
    void display() const;
    int size() const; //return total no of matches
};

class SearchReplace {
private:
    int nextBatchId; //gives unique id to replace all function so it helps us in undo()
    bool isMatchAt(const string& text, const string& word, int start) const;
    //checks if the word matches at the starting index
public:
    SearchReplace();
    void searchWord(Document& doc, const string& word); //first occurrence
    void findAll(Document& doc, const string& word, ResultArray& results);//all occurrence
    void replaceOne(Document& doc, const string& oldWord, const string& newWord, UndoStack& undoStack);
    void replaceAll(Document& doc, const string& oldWord, const string& newWord, UndoStack& undoStack);
};

#endif
