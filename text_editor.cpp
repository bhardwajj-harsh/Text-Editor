#include "text_editor.h"
#include <algorithm>

TextEditor::TextEditor() : cursorPosition(0) {}

void TextEditor::insertText(const std::string& text) {
    if (text.empty()) return;
    
    // Insert text at current cursor position
    content.insert(cursorPosition, text);
    
    // Create and push operation to undo stack
    Operation insertOp(OperationType::INSERT, text, cursorPosition);
    undoStack.push(insertOp);
    
    // Clear redo stack when new operation is performed
    clearRedoStack();
    
    // Move cursor to end of inserted text
    cursorPosition += text.length();
}

void TextEditor::deleteText(size_t length) {
    if (length == 0 || cursorPosition >= content.length()) return;
    
    // Calculate actual deletion length (don't go beyond content)
    size_t actualLength = std::min(length, content.length() - cursorPosition);
    
    // Extract text to be deleted for undo operation
    std::string deletedText = content.substr(cursorPosition, actualLength);
    
    // Delete text from content
    content.erase(cursorPosition, actualLength);
    
    // Create and push operation to undo stack
    Operation deleteOp(OperationType::DELETE, deletedText, cursorPosition);
    undoStack.push(deleteOp);
    
    // Clear redo stack when new operation is performed
    clearRedoStack();
}

void TextEditor::undo() {
    if (!canUndo()) {
        std::cout << "Nothing to undo!" << std::endl;
        return;
    }
    
    // Get the last operation from undo stack
    Operation lastOp = undoStack.top();
    undoStack.pop();
    
    // Apply reverse operation
    if (lastOp.type == OperationType::INSERT) {
        // Reverse of insert is delete
        content.erase(lastOp.position, lastOp.text.length());
        cursorPosition = lastOp.position;
    } else {
        // Reverse of delete is insert
        content.insert(lastOp.position, lastOp.text);
        cursorPosition = lastOp.position + lastOp.text.length();
    }
    
    // Push the reverse operation to redo stack
    Operation reverseOp = lastOp.createReverse();
    redoStack.push(reverseOp);
}

void TextEditor::redo() {
    if (!canRedo()) {
        std::cout << "Nothing to redo!" << std::endl;
        return;
    }
    
    // Get the operation from redo stack
    Operation redoOp = redoStack.top();
    redoStack.pop();
    
    // Reapply the operation
    if (redoOp.type == OperationType::INSERT) {
        content.insert(redoOp.position, redoOp.text);
        cursorPosition = redoOp.position + redoOp.text.length();
    } else {
        content.erase(redoOp.position, redoOp.text.length());
        cursorPosition = redoOp.position;
    }
    
    // Push the operation back to undo stack
    Operation undoOp = redoOp.createReverse();
    undoStack.push(undoOp);
}

bool TextEditor::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    file << content;
    file.close();
    std::cout << "Content saved to " << filename << std::endl;
    return true;
}

bool TextEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for reading: " << filename << std::endl;
        return false;
    }
    
    // Clear current content and stacks
    content.clear();
    clearRedoStack();
    while (!undoStack.empty()) {
        undoStack.pop();
    }
    cursorPosition = 0;
    
    // Read file content
    std::string line;
    while (std::getline(file, line)) {
        content += line + "\n";
    }
    
    // Remove trailing newline if it was added
    if (!content.empty() && content.back() == '\n') {
        content.pop_back();
    }
    
    file.close();
    std::cout << "Content loaded from " << filename << std::endl;
    return true;
}

void TextEditor::display() {
    std::cout << "\n=== Text Editor ===" << std::endl;
    std::cout << "Content: " << (content.empty() ? "(empty)" : content) << std::endl;
    std::cout << "Cursor position: " << cursorPosition << std::endl;
    std::cout << "Content length: " << content.length() << std::endl;
    
    // Show cursor position visually
    if (!content.empty()) {
        std::cout << "Cursor view: ";
        for (size_t i = 0; i < content.length(); ++i) {
            if (i == cursorPosition) {
                std::cout << "|";
            }
            std::cout << content[i];
        }
        if (cursorPosition == content.length()) {
            std::cout << "|";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Cursor view: |" << std::endl;
    }
    
    std::cout << "Undo stack size: " << undoStack.size() << std::endl;
    std::cout << "Redo stack size: " << redoStack.size() << std::endl;
    std::cout << "===================" << std::endl;
}

void TextEditor::setCursor(size_t position) {
    if (position <= content.length()) {
        cursorPosition = position;
    } else {
        cursorPosition = content.length();
    }
}

void TextEditor::clearRedoStack() {
    while (!redoStack.empty()) {
        redoStack.pop();
    }
}
