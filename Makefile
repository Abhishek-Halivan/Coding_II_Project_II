# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Target executable name
TARGET = library

# Source files
SOURCES = main.cpp Book.cpp Member.cpp RegularMember.cpp PremiumMember.cpp BookRepository.cpp MyLibrary.cpp

# Object files (replace .cpp with .o)
OBJECTS = $(SOURCES:.cpp=.o)

# Default target - builds the executable
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Cleaned up build files"

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
