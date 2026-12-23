#include "Document.h"
#include <iostream>

using namespace std;

Document::Document() : head(nullptr), totalLines(0) {}
Document::~Document() { clearDocument(); }

void Document::createDocument() { clearDocument(); }

void Document::clearDocument() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    totalLines = 0;
}

void Document::displayDocument() const {
    if (head == nullptr) {
        cout << "Document is empty.\n";
        return;
    }
    const Node* current = head;
    int number = 1;
    while (current != nullptr) {
        cout << number++ << ". " << current->text << '\n';
        current = current->next;
    }
}

int Document::getLineCount() const { return totalLines; }

int Document::countCharacters() const {
    int total = 0;
    const Node* current = head;
    while (current != nullptr) {
        total += static_cast<int>(current->text.length());
        current = current->next;
    }
    return total; // Does not include newline separators.
}

bool Document::insertLine(int lineNumber, const string& text) {
    if (lineNumber < 1 || lineNumber > totalLines + 1) return false;
    Node* newNode = new Node(text);
    if (lineNumber == 1) {
        newNode->next = head;
        head = newNode;
    } else {
        Node* previous = head;
        for (int i = 1; i < lineNumber - 1; ++i) previous = previous->next;
        newNode->next = previous->next;
        previous->next = newNode;
    }
    ++totalLines;
    return true;
}

bool Document::insertText(int lineNumber, int position, const string& text) {
    if (lineNumber < 1 || lineNumber > totalLines || position < 1) return false;
    Node* current = head;
    for (int i = 1; i < lineNumber; ++i) current = current->next;
    if (position > static_cast<int>(current->text.length()) + 1) return false;
    current->text.insert(static_cast<size_t>(position - 1), text);
    return true;
}

bool Document::deleteLine(int lineNumber) {
    if (lineNumber < 1 || lineNumber > totalLines) return false;
    Node* target;
    if (lineNumber == 1) {
        target = head;
        head = head->next;
    } else {
        Node* previous = head;
        for (int i = 1; i < lineNumber - 1; ++i) previous = previous->next;
        target = previous->next;
        previous->next = target->next;
    }
    delete target;
    --totalLines;
    return true;
}

bool Document::deleteLines(int startLine, int endLine) {
    if (startLine < 1 || endLine > totalLines || startLine > endLine) return false;
    for (int line = endLine; line >= startLine; --line) deleteLine(line);
    return true;
}

bool Document::deleteSelectedLines(const int lines[], int count) {
    if (lines == nullptr || count <= 0) return false;
    // Validate all entries and reject duplicates before changing the document.
    for (int i = 0; i < count; ++i) {
        if (lines[i] < 1 || lines[i] > totalLines) return false;
        for (int j = i + 1; j < count; ++j) if (lines[i] == lines[j]) return false;
    }
    // Delete highest line numbers first so earlier positions remain unchanged.
    // Use a local copy for sorting.
    int* sorted = new int[count];
    for (int i = 0; i < count; ++i) sorted[i] = lines[i];
    for (int i = 0; i < count - 1; ++i)
        for (int j = i + 1; j < count; ++j)
            if (sorted[i] < sorted[j]) { int temp = sorted[i]; sorted[i] = sorted[j]; sorted[j] = temp; }
    for (int i = 0; i < count; ++i) deleteLine(sorted[i]);
    delete[] sorted;
    return true;
}

bool Document::deleteText(int lineNumber, int position, int length) {
    if (lineNumber < 1 || lineNumber > totalLines || position < 1 || length <= 0) return false;
    Node* current = head;
    for (int i = 1; i < lineNumber; ++i) current = current->next;
    if (position > static_cast<int>(current->text.length())) return false;
    if (position - 1 + length > static_cast<int>(current->text.length())) return false;
    current->text.erase(static_cast<size_t>(position - 1), static_cast<size_t>(length));
    return true;
}

string Document::getLine(int lineNumber) const {
    if (lineNumber < 1 || lineNumber > totalLines) return "";
    const Node* current = head;
    for (int i = 1; i < lineNumber; ++i) current = current->next;
    return current->text;
}

bool Document::updateLine(int lineNumber, const string& newText) {
    if (lineNumber < 1 || lineNumber > totalLines) return false;
    Node* current = head;
    for (int i = 1; i < lineNumber; ++i) current = current->next;
    current->text = newText;
    return true;
}
