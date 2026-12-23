#include "searchreplace.h"
#include <iostream>

using namespace std;

ResultArray::ResultArray() : data(new MatchLocation[2]), capacity(2), count(0) {}
ResultArray::~ResultArray() { delete[] data; }

void ResultArray::resize() {
    int newCapacity = capacity * 2;
    MatchLocation* resizearray = new MatchLocation[newCapacity];
    for (int i = 0; i < count; ++i) 
    // copy all data of previous one to new one 
    resizearray[i] = data[i];
    delete[] data;
    data = resizearray; //deleting old array 
    capacity = newCapacity; //update new one capacity 
}

void ResultArray::add(int line, int pos)
 {
    if (count == capacity) 
    resize();
    data[count].line = line;
    data[count].pos = pos;
    ++count;
}

void ResultArray::clear() 
{ count = 0; } // logically resets the array before a new search 
int ResultArray::size() const 
{ return count; }

void ResultArray::display() const 
{
    if (count == 0) {
        cout << "No matches found.\n";
        return;
    }// print line and pos that store by add()
    cout << "Found " << count << " match(es):\n";
    for (int i = 0; i < count; ++i)
        cout << "Line " << data[i].line << ", Position " << data[i].pos << '\n';
}

SearchReplace::SearchReplace() : nextBatchId(1) {}
// check to see if Word matches text starting at index start(FROM WHERE WE WANT TO START )
bool SearchReplace::isMatchAt(const string& text, const string& word, int start) const 
{
//  enough characters remain in text
    if (word.empty() || start < 0 || start + static_cast<int>(word.length()) > static_cast<int>(text.length()))
     return false;
    for (int i = 0; i < static_cast<int>(word.length()); ++i)// CHECK IS OUR WORD(EACH CHARACTER) MATCHES OR NOT 
        if (text[start + i] != word[i]) 
        return false;// IF ANY CHARCTER IS NOT MATCH THEN IT RETURE FALSE 
    return true;
}

void SearchReplace::searchWord(Document& doc, const string& word) 
{
    if (word.empty())
     { cout << "Search text cannot be empty.\n";
         return; }

    for (int line = 1; line <= doc.getLineCount(); ++line)//FIRST LINE TILL LAST
    {
        string text = doc.getLine(line);// GET LINE FROM DOCS AND PUT IT INTO TXT VARAIBLE
        for (int i = 0; i <= static_cast<int>(text.length()) - static_cast<int>(word.length()); ++i) {
            if (isMatchAt(text, word, i)) 
            {
                cout << "Text found at line " << line << ", position " << i + 1 << ".\n";
                return;// AS IT IF FIRST OCCURRENCE FUNCTION 
            }
        }
    }
    cout << "Text not found.\n";
}

void SearchReplace::findAll(Document& doc, const string& word, ResultArray& results)
 {
    results.clear();//CLEAR PREVIOUS SEARCH
    if (word.empty())
     { cout << "Search text cannot be empty.\n"; 
        return; }
    for (int line = 1; line <= doc.getLineCount(); ++line) {
        string text = doc.getLine(line);
        for (int i = 0; i <= static_cast<int>(text.length()) - static_cast<int>(word.length()); ++i)
            if (isMatchAt(text, word, i))
             results.add(line, i + 1);
    }
    results.display();// CUZ WE NEED ALL POSSIBLE OCCURRENCE THATS WHY WE DONT RETURN 
}

void SearchReplace::replaceOne(Document& doc, const string& oldWord, const string& newWord, UndoStack& undoStack) {
    if (oldWord.empty()) 
    { 
        cout << "Text to replace cannot be empty.\n";
         return; }
    for (int line = 1; line <= doc.getLineCount(); ++line)
     {
        string text = doc.getLine(line);
        for (int i = 0; i <= static_cast<int>(text.length()) - static_cast<int>(oldWord.length()); ++i) {
            // so the full word can still fit inside the line
            if (isMatchAt(text, oldWord, i))// IS OUR TXT MATCHES TO I 
            {// DELETING AND COUNTING THE LENGHT OF OLD WORD 
                if (doc.deleteText(line, i + 1, static_cast<int>(oldWord.length())) &&
                    (newWord.empty() || doc.insertText(line, i + 1, newWord))) 
                    {
                    UndoAction action = {"REPLACE", line, i + 1, oldWord, newWord, 0};
                    undoStack.push(action);//PUSH IT TO STACK SO WE CAN DO UNDO
                    cout << "First occurrence replaced.\n";
                } 
                else cout << "Replacement failed.\n";
                return;
            }
        }
    }
    cout << "Text not found.\n";
}

void SearchReplace::replaceAll(Document& doc, const string& oldWord, const string& newWord, UndoStack& undoStack) {
    if (oldWord.empty()) 
    { 
        cout << "Text to replace cannot be empty.\n";
         return; 
        }

    int replacements = 0; //COUNT TOTAL NO OF REPLACEMENT
    int batch = nextBatchId++;//if we have to apply replace all call the same batch ID so one Undo reverses them together
    for (int line = 1; line <= doc.getLineCount(); ++line) 
    {
        int position = 0;//START FROM INDEX
        while (true) 
        {
            string text = doc.getLine(line);
            bool found = false;
            for (int i = position; i <= static_cast<int>(text.length()) - static_cast<int>(oldWord.length()); ++i) {
                if (isMatchAt(text, oldWord, i)) 
                {
                    if (doc.deleteText(line, i + 1, static_cast<int>(oldWord.length())) &&
                        (newWord.empty() || doc.insertText(line, i + 1, newWord)))
                         {
                        UndoAction action = {"REPLACE", line, i + 1, oldWord, newWord, batch};
                        undoStack.push(action);
                        ++replacements; //MEANS IT REPLACES ONE AND INCREMENT 
                        position = i + static_cast<int>(newWord.length());
                        found = true;
                    }
                    break;
                }
            }
            if (!found) break;
        }
    }
    cout << replacements << " occurrence(s) replaced.\n";
}
