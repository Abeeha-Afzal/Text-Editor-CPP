#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Document.h"
#include "undo.h"
#include "searchreplace.h"

using namespace std;

int readNumber(const string& message) {
    string input;
    int number;
    char extra;
    while (true) {
        cout << message;
        getline(cin, input);
        stringstream stream(input);
        if ((stream >> number) && !(stream >> extra)) return number;
        cout << "Invalid input. Please enter a whole number.\n";
    }
}

string readText(const string& message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

bool openDocument(Document& doc, string& filename, UndoStack& undoStack) {
    string path = readText("Enter file name/path: ");
    ifstream input(path.c_str());
    if (!input.is_open()) {
        cout << "Error: Could not open that file. Your current document was not changed.\n";
        return false;
    }
    Document loaded;
    string line;
    while (getline(input, line)) loaded.insertLine(loaded.getLineCount() + 1, line);
    if (input.bad()) {
        cout << "Error while reading the file. Your current document was not changed.\n";
        return false;
    }
    doc.clearDocument();
    for (int i = 1; i <= loaded.getLineCount(); ++i) doc.insertLine(doc.getLineCount() + 1, loaded.getLine(i));
    filename = path;
    undoStack.clear();
    cout << "Document opened successfully.\n";
    return true;
}

bool saveDocument(const Document& doc, const string& filename) {
    if (filename.empty()) {
        cout << "No filename is set. Choose Save As first.\n";
        return false;
    }
    ofstream output(filename.c_str());
    if (!output.is_open()) {
        cout << "Error: Could not save the file.\n";
        return false;
    }
    for (int i = 1; i <= doc.getLineCount(); ++i) {
        output << doc.getLine(i);
        if (i < doc.getLineCount()) output << '\n';
    }
    if (!output.good()) {
        cout << "An error occurred while writing the file.\n";
        return false;
    }
    cout << "Document saved successfully as " << filename << ".\n";
    return true;
}

int main() {
    Document doc;
    UndoStack undoStack;
    SearchReplace search;
    ResultArray results;
    string filename;
    int choice = -1;
    // Pre-loads sample data into the document at startup for quick testing
    doc.insertLine(1, "Welcome to Data Structures Project.");
    doc.insertLine(2, "Data structures make C++ powerful.");
    doc.insertLine(3, "Programmer like C++ programming and problem solving.");
    filename = "sample.txt";
    saveDocument(doc, filename);

    do {
        cout << "\n====================================\n";
        cout << "          SIMPLE TEXT EDITOR\n";
        cout << "====================================\n";
        cout << "Current file: " << (filename.empty() ? "(untitled)" : filename) << "\n\n";
        cout << "1.  Create New Document\n";
        cout << "2.  Open Existing Document\n";
        cout << "3.  Save Document\n";
        cout << "4.  Save As\n";
        cout << "5.  Insert New Line\n";
        cout << "6.  Insert Text in a Line\n";
        cout << "7.  Delete a Line\n";
        cout << "8.  Delete Text\n";
        cout << "9.  Display Document\n";
        cout << "10. Count Lines and Characters\n";
        cout << "11. Search First Occurrence\n";
        cout << "12. Find All Occurrences\n";
        cout << "13. Replace First Occurrence\n";
        cout << "14. Replace All Occurrences\n";
        cout << "15. Undo Last Operation\n";
        cout << "16. View Undo History\n";
        cout << "17. Delete a Range of Lines\n";
        cout << "0.  Exit\n";

        choice = readNumber("\nEnter your choice: ");
        int line, position, length;
        string text, oldWord, newWord;

        switch (choice) {
        case 1:
            doc.createDocument();
            undoStack.clear();
            filename.clear();
            cout << "New document created.\n";
            break;
        case 2:
            openDocument(doc, filename, undoStack);
            break;
        case 3:
            saveDocument(doc, filename);
            break;
        case 4: {
            string newFilename = readText("Enter file name/path to save as: ");
            if (!newFilename.empty() && saveDocument(doc, newFilename)) filename = newFilename;
            else if (newFilename.empty()) cout << "File name cannot be empty.\n";
            break;
        }
        case 5: {
            line = readNumber("Insert at line number: ");
            text = readText("Enter line text: ");
            if (doc.insertLine(line, text)) {
                UndoAction action = {"INSERT_LINE", line, 1, "", text, 0};
                undoStack.push(action);
                cout << "Line inserted.\n";
            } else cout << "Invalid line number. Valid range is 1 to " << doc.getLineCount() + 1 << ".\n";
            break;
        }
        case 6:
            line = readNumber("Line number: ");
            position = readNumber("Character position (1-based): ");
            text = readText("Text to insert: ");
            if (text.empty()) { cout << "Nothing was inserted because the text is empty.\n"; break; }
            if (doc.insertText(line, position, text)) {
                UndoAction action = {"INSERT", line, position, "", text, 0};
                undoStack.push(action);
                cout << "Text inserted.\n";
            } else cout << "Invalid line number or character position.\n";
            break;
        case 7: {
            line = readNumber("Line number to delete: ");
            string oldLine = doc.getLine(line);
            if (line >= 1 && line <= doc.getLineCount() && doc.deleteLine(line)) {
                UndoAction action = {"DELETE_LINE", line, 1, oldLine, "", 0};
                undoStack.push(action);
                cout << "Line deleted.\n";
            } else cout << "Invalid line number.\n";
            break;
        }
        case 8:
            line = readNumber("Line number: ");
            position = readNumber("Starting character position (1-based): ");
            length = readNumber("Number of characters to delete: ");
            if (line >= 1 && line <= doc.getLineCount() && position >= 1 && length > 0 &&
                position - 1 + length <= static_cast<int>(doc.getLine(line).length())) {
                string removed = doc.getLine(line).substr(static_cast<size_t>(position - 1), static_cast<size_t>(length));
                if (doc.deleteText(line, position, length)) {
                    UndoAction action = {"DELETE", line, position, removed, "", 0};
                    undoStack.push(action);
                    cout << "Text deleted.\n";
                }
            } else cout << "Invalid line, position, or deletion length.\n";
            break;
        case 9:
            doc.displayDocument();
            break;
        case 10:
            cout << "Total lines: " << doc.getLineCount() << "\n";
            cout << "Total characters (excluding newline separators): " << doc.countCharacters() << "\n";
            break;
        case 11:
            text = readText("Enter text to search: ");
            search.searchWord(doc, text);
            break;
        case 12:
            text = readText("Enter text to find all occurrences of: ");
            search.findAll(doc, text, results);
            break;
        case 13:
            oldWord = readText("Enter text to find: ");
            newWord = readText("Enter replacement text: ");
            search.replaceOne(doc, oldWord, newWord, undoStack);
            break;
        case 14:
            oldWord = readText("Enter text to find: ");
            newWord = readText("Enter replacement text: ");
            search.replaceAll(doc, oldWord, newWord, undoStack);
            break;
        case 15:
            undoStack.undo(doc);
            break;
        case 16:
            undoStack.showHistory();
            break;
        case 17: {
            int first = readNumber("Starting line number: ");
            int last = readNumber("Ending line number: ");
            if (first < 1 || last < first || last > doc.getLineCount()) {
                cout << "Invalid line range.\n";
                break;
            }
            // Remove from bottom to top and record in one undo batch.
            static int nextLineBatchId = 1000000;
            int batchId = nextLineBatchId++;
            for (int current = last; current >= first; --current) {
                string removedLine = doc.getLine(current);
                if (doc.deleteLine(current)) {
                    UndoAction action = {"DELETE_LINE", current, 1, removedLine, "", batchId};
                    undoStack.push(action);
                }
            }
            cout << "Line range deleted. Use Undo to restore the range.\n";
            break;
        }
        case 0:
            cout << "Exiting Text Editor. Goodbye!\n";
            break;
        default:
            cout << "Invalid menu choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
