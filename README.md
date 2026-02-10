# Library Management System

A C++ library management system built to demonstrate OOP concepts for Coding Camp II.

## What This Project Does

This is a simple library system where you can add books, register members, and manage borrowing/returning. It's designed to show object-oriented programming principles in action.

### OOP Concepts Used

**Encapsulation**
- Book class keeps title, author, and ISBN private
- Can only access/modify through getters and setters

**Inheritance**
- Base Member class → RegularMember and PremiumMember inherit from it
- Regular members: 3 book limit
- Premium members: 5 book limit

**Abstraction**
- AbstractLibrary defines what any library should do
- MyLibrary implements the actual functionality

**Composition & Association**
- MyLibrary has a BookRepository (composition)
- Members temporarily link to books when borrowing (association)

**Error Handling**
- Can't add duplicate ISBNs
- Can't register duplicate member IDs
- Validates empty inputs
- Enforces borrowing limits
- Checks book availability

## Files in This Project

```
Book.h / Book.cpp           - Book class
Member.h / Member.cpp       - Base member class  
RegularMember.h / .cpp      - Regular member (3 books max)
PremiumMember.h / .cpp      - Premium member (5 books max)
AbstractLibrary.h           - Abstract library interface
BookRepository.h / .cpp     - Manages book collection
MyLibrary.h / MyLibrary.cpp - Actual library implementation
main.cpp                    - Demo + interactive menu
```

## Compiling

With g++:
```bash
g++ -o library main.cpp Book.cpp Member.cpp RegularMember.cpp PremiumMember.cpp BookRepository.cpp MyLibrary.cpp
```

Or just:
```bash
make
```

## Running It

```bash
./library
```

## How It Works

The program starts with a demo showing Scarlett, Leo, and Ryan using the library. After that, you get an interactive menu where you can:

1. Add books
2. Register members (regular or premium)
3. Borrow books
4. Return books
5. See all books and their status
6. See all members and what they borrowed
7. Run the demo again
8. Exit

Everything validates your input and gives you error messages if something's wrong.

## Testing Errors

Want to see the error handling? Run the test program:
```bash
g++ -o test_errors test_errors.cpp Book.cpp Member.cpp RegularMember.cpp PremiumMember.cpp BookRepository.cpp MyLibrary.cpp
./test_errors
```

It tests duplicate ISBNs, duplicate IDs, borrowing restrictions, etc.

## Ideas for Future Work

- Add due dates and late fees
- Search by title or author
- Save/load data from files
- Different member types (student, faculty)
- Book recommendations

## Notes

This was built for Coding Camp II to demonstrate OOP concepts. The code uses proper C++ style with header/source separation, encapsulation, inheritance, and polymorphism.

## Architecture

For a complete design overview, see [ARCHITECTURE.md](ARCHITECTURE.md) which includes:
- System architecture diagrams
- Class relationships and design patterns
- SOLID principles implementation
- Data flow diagrams
- Error handling strategy
- Memory management model
- Extensibility points

## AI Usage in This Project

This project was built as a collaboration between me and AI - about 50/50 contribution.

**What I Did **
- Defined the system requirements and overall design goals
- Decided which OOP concepts to demonstrate and how
- Structured the class hierarchy (Member → Regular/Premium)
- Designed the relationships (composition, association, aggregation)
- Tested the entire system thoroughly
- Made design decisions (borrowing limits, error handling approach)
- Selected the demo scenario
- Reviewed and Refined all the code
- Ensured project requirements were met

**What AI Did **
- Generated the initial class structure and boilerplate code
- Implemented getters/setters and basic methods
- Created the interactive menu system
- Wrote most of the error handling validation code
- Generated the architecture documentation and diagrams
- Helped with proper header/source file organization
- Wrote comments and documentation
- Created the README structure and content
- Fixed compilation warnings and syntax issues

**Collaborative Parts**
- I designed the architecture, AI implemented it
- I specified error cases, AI wrote the validation code
- I defined class relationships, AI wrote the connecting code
- I tested and found issues, AI helped fix them