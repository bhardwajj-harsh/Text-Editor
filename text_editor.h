#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <iostream>
#include <stack>
#include <string>
#include <fstream>
#include <vector>

// Enum to represent different types of operations
enum class OperationType {
    INSERT,
    DELETE
};

// Class to represent a single operation
class Operation {
public:
    OperationType type;
    std::string text;
    size_t position;
    
    Operation(OperationType t, const std::string& txt, size_t pos)
        : type(t), text(txt), position(pos) {}
    
    // Create reverse operation for undo
    Operation createReverse() const {
        if (type == OperationType::INSERT) {
            return Operation(OperationType::DELETE, text, position);
        } else {
            return Operation(OperationType::INSERT, text, position);
        }
    }
};

// Main Text Editor class
class TextEditor {
private:
    std::string content;
    std::stack<Operation> undoStack;
    std::stack<Operation> redoStack;
    size_t cursorPosition;
    
public:
    TextEditor();
    
    // Core functionality
    void insertText(const std::string& text);
    void deleteText(size_t length);
    void undo();
    void redo();
    
    // File operations
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    
    // Display and navigation
    void display();
    void setCursor(size_t position);
    size_t getCursor() const { return cursorPosition; }
    std::string getContent() const { return content; }
    
    // Utility functions
    void clearRedoStack();
    bool canUndo() const { return !undoStack.empty(); }
    bool canRedo() const { return !redoStack.empty(); }
};

#endif // TEXT_EDITOR_H
