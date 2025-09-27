# Text Editor with Undo/Redo Functionality

A command-line text editor implemented in C++ using Data Structures and Algorithms (DSA) concepts, specifically stacks for implementing undo/redo operations.

## Features

- **Text Operations**: Insert and delete text at any position
- **Undo/Redo**: Full undo/redo functionality using two stacks
- **Cursor Management**: Navigate and position cursor anywhere in the text
- **File Operations**: Save and load text from files
- **Real-time Display**: See current state, cursor position, and stack sizes

## Core DSA Concepts Used

### Two-Stack System
- **Undo Stack**: Tracks all operations performed on the text
- **Redo Stack**: Stores undone operations for potential redo

### Operation Management
1. **Insert Text** → Push INSERT operation to Undo stack
2. **Delete Text** → Push DELETE operation to Undo stack
3. **Undo** → Pop from Undo stack, apply reverse operation, push to Redo stack
4. **Redo** → Pop from Redo stack, reapply operation, push to Undo stack

## Data Structures

### Operation Class
```cpp
class Operation {
    OperationType type;    // INSERT or DELETE
    std::string text;      // Text involved in operation
    size_t position;       // Position where operation occurred
};
```

### TextEditor Class
```cpp
class TextEditor {
private:
    std::string content;           // Current text content
    std::stack<Operation> undoStack;  // Stack for undo operations
    std::stack<Operation> redoStack;  // Stack for redo operations
    size_t cursorPosition;         // Current cursor position
};
```

## Compilation and Usage

### Compile
```bash
make
```

### Run
```bash
make run
# or
./text_editor
```

### Clean
```bash
make clean
```

## Menu Options

1. **Insert text** - Add text at current cursor position
2. **Delete text** - Remove specified number of characters
3. **Set cursor position** - Move cursor to specific position
4. **Undo** - Reverse the last operation
5. **Redo** - Reapply the last undone operation
6. **Display content** - Show full editor state
7. **Save to file** - Write content to a file
8. **Load from file** - Read content from a file
9. **Clear all content** - Reset the editor
0. **Exit** - Quit the program

## Example Usage

1. Start the editor
2. Insert some text: "Hello World"
3. Move cursor and insert more: "Hello Beautiful World"
4. Delete some text: "Hello Beautiful"
5. Undo to restore: "Hello Beautiful World"
6. Redo to delete again: "Hello Beautiful"
7. Save to file for later use

## Technical Implementation

- **Stack Operations**: O(1) for push/pop operations
- **String Operations**: Efficient insertion and deletion using std::string
- **Memory Management**: Automatic cleanup using RAII principles
- **Error Handling**: Proper validation for file operations and bounds checking

## Educational Value

This project demonstrates:
- Stack data structure implementation
- Command pattern for operations
- State management in applications
- File I/O operations
- C++ object-oriented programming
- User interface design for command-line applications
