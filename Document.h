#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

struct Node {
    std::string text;
    Node* next;
    explicit Node(const std::string& value = "") : text(value), next(nullptr) {}
};

class Document {
private:
    Node* head;
    int totalLines;

public:
    Document();
    ~Document();
    Document(const Document&) = delete;
    Document& operator=(const Document&) = delete;

    void createDocument();
    void clearDocument();
    void displayDocument() const;
    int getLineCount() const;
    int countCharacters() const;
    bool insertLine(int lineNumber, const std::string& text);
    bool insertText(int lineNumber, int position, const std::string& text);
    bool deleteLine(int lineNumber);
    bool deleteLines(int startLine, int endLine);
    bool deleteSelectedLines(const int lines[], int count);
    bool deleteText(int lineNumber, int position, int length);
    std::string getLine(int lineNumber) const;
    bool updateLine(int lineNumber, const std::string& newText);
};

#endif
