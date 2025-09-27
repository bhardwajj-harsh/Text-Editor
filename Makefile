CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = text_editor
SOURCES = main.cpp text_editor.cpp
HEADERS = text_editor.h

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: clean run
