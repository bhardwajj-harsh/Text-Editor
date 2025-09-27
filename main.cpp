#include "text_editor.h"
#include <iostream>
#include <string>
#include <limits>

void printMenu() {
    std::cout << "\n=== Text Editor Menu ===" << std::endl;
    std::cout << "1. Insert text" << std::endl;
    std::cout << "2. Delete text" << std::endl;
    std::cout << "3. Set cursor position" << std::endl;
    std::cout << "4. Undo" << std::endl;
    std::cout << "5. Redo" << std::endl;
    std::cout << "6. Display content" << std::endl;
    std::cout << "7. Save to file" << std::endl;
    std::cout << "8. Load from file" << std::endl;
    std::cout << "9. Clear all content" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "========================" << std::endl;
    std::cout << "Enter your choice: ";
}

void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    TextEditor editor;
    int choice;
    std::string input;
    size_t position;
    size_t length;
    std::string filename;
    
    std::cout << "Welcome to the Text Editor with Undo/Redo functionality!" << std::endl;
    std::cout << "This editor uses Data Structures (Stacks) to implement undo/redo operations." << std::endl;
    
    while (true) {
        printMenu();
        std::cin >> choice;
        clearInputBuffer();
        
        switch (choice) {
            case 1: {
                std::cout << "Enter text to insert: ";
                std::getline(std::cin, input);
                editor.insertText(input);
                std::cout << "Text inserted successfully!" << std::endl;
                break;
            }
            
            case 2: {
                std::cout << "Enter number of characters to delete: ";
                std::cin >> length;
                clearInputBuffer();
                editor.deleteText(length);
                std::cout << "Text deleted successfully!" << std::endl;
                break;
            }
            
            case 3: {
                std::cout << "Enter cursor position (0-" << editor.getContent().length() << "): ";
                std::cin >> position;
                clearInputBuffer();
                editor.setCursor(position);
                std::cout << "Cursor position set to " << position << std::endl;
                break;
            }
            
            case 4: {
                editor.undo();
                break;
            }
            
            case 5: {
                editor.redo();
                break;
            }
            
            case 6: {
                editor.display();
                break;
            }
            
            case 7: {
                std::cout << "Enter filename to save: ";
                std::getline(std::cin, filename);
                editor.saveToFile(filename);
                break;
            }
            
            case 8: {
                std::cout << "Enter filename to load: ";
                std::getline(std::cin, filename);
                editor.loadFromFile(filename);
                break;
            }
            
            case 9: {
                std::cout << "Are you sure you want to clear all content? (y/n): ";
                char confirm;
                std::cin >> confirm;
                clearInputBuffer();
                if (confirm == 'y' || confirm == 'Y') {
                    // Clear content by creating a new editor
                    editor = TextEditor();
                    std::cout << "Content cleared!" << std::endl;
                }
                break;
            }
            
            case 0: {
                std::cout << "Thank you for using the Text Editor!" << std::endl;
                return 0;
            }
            
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
                break;
            }
        }
        
        // Show current state after each operation
        if (choice != 6 && choice != 0) {
            std::cout << "\nCurrent state:" << std::endl;
            std::cout << "Content: \"" << editor.getContent() << "\"" << std::endl;
            std::cout << "Cursor: " << editor.getCursor() << std::endl;
            std::cout << "Can undo: " << (editor.canUndo() ? "Yes" : "No") << std::endl;
            std::cout << "Can redo: " << (editor.canRedo() ? "Yes" : "No") << std::endl;
        }
    }
    
    return 0;
}
