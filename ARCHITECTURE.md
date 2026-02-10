# Architecture & Design

## Overview

This document explains how the library system is structured and why I designed it this way. The goal was to use OOP concepts properly while keeping things simple and maintainable.

## High-Level Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                        Main Program                          │
│                         (main.cpp)                           │
└──────────────────────┬──────────────────────────────────────┘
                       │
                       │ creates and manages
                       ▼
              ┌────────────────┐
              │   MyLibrary    │◄──────── implements ──────┐
              │  (Concrete)    │                           │
              └────────┬───────┘                           │
                       │                          ┌────────────────────┐
                       │ owns (composition)       │ AbstractLibrary    │
                       │                          │   (Interface)      │
                       ▼                          └────────────────────┘
          ┌─────────────────────┐
          │  BookRepository     │
          │  (manages books)    │
          └──────────┬──────────┘
                     │
                     │ contains
                     ▼
              ┌─────────────┐
              │    Book     │
              │(Encapsulated)│
              └─────────────┘

         ┌─────────────────────────────┐
         │      Member Hierarchy       │
         │                             │
         │     ┌──────────────┐        │
         │     │    Member    │        │
         │     │   (Base)     │        │
         │     └───────┬──────┘        │
         │             │               │
         │     ┌───────┴────────┐      │
         │     │                │      │
         │     ▼                ▼      │
         │ ┌─────────┐    ┌──────────┐ │
         │ │Regular  │    │ Premium  │ │
         │ │Member   │    │ Member   │ │
         │ │(3 books)│    │(5 books) │ │
         │ └─────────┘    └──────────┘ │
         └─────────────────────────────┘
                     │
                     │ associates with
                     ▼
              ┌─────────────┐
              │    Book     │
              │ (borrowed)  │
              └─────────────┘
```

## Class Breakdown

### Book Class - Encapsulation in Action
```
┌─────────────────────────────┐
│          Book               │
├─────────────────────────────┤
│ - title: string             │
│ - author: string            │
│ - isbn: string              │
├─────────────────────────────┤
│ + Book(title, author, isbn) │
│ + getTitle(): string        │
│ + getAuthor(): string       │
│ + getIsbn(): string         │
│ + setTitle(string)          │
│ + setAuthor(string)         │
│ + setIsbn(string)           │
│ + displayInfo()             │
└─────────────────────────────┘
```
**Why this design?**
- Keep all the data private so nobody can mess with it directly
- Use getters/setters to control access
- This is basic encapsulation - one of the core OOP principles

### Member Hierarchy - Inheritance & Polymorphism
```
                ┌──────────────────────────────┐
                │        Member (Base)         │
                ├──────────────────────────────┤
                │ # name: string               │
                │ # memberId: int              │
                │ # borrowedBooks: vector      │
                │ # maxBooksAllowed: int       │
                ├──────────────────────────────┤
                │ + Member(name, id, max)      │
                │ + virtual borrowBook()       │
                │ + virtual returnBook()       │
                │ + virtual displayInfo()      │
                │ + canBorrowMore(): bool      │
                └──────────────┬───────────────┘
                               │
                ┌──────────────┴──────────────┐
                │                             │
                ▼                             ▼
    ┌─────────────────────┐      ┌─────────────────────┐
    │  RegularMember      │      │  PremiumMember      │
    ├─────────────────────┤      ├─────────────────────┤
    │ maxBooks = 3        │      │ maxBooks = 5        │
    ├─────────────────────┤      ├─────────────────────┤
    │ + RegularMember()   │      │ + PremiumMember()   │
    │ + displayInfo()     │      │ + displayInfo()     │
    └─────────────────────┘      └─────────────────────┘
```
**How it works:**
- Base Member class has common stuff (name, ID, borrowing logic)
- Child classes (Regular/Premium) inherit from it
- Each type has different borrowing limits - that's polymorphism

### Library System - Using Abstraction
```
        ┌────────────────────────────────┐
        │   AbstractLibrary (Interface)  │
        ├────────────────────────────────┤
        │ + addBook() = 0                │
        │ + borrowBook() = 0             │
        │ + returnBook() = 0             │
        │ + displayBooks() = 0           │
        └────────────┬───────────────────┘
                     │
                     │ implements
                     ▼
        ┌────────────────────────────────┐
        │        MyLibrary               │
        ├────────────────────────────────┤
        │ - bookRepo: BookRepository     │◄──── Composition
        │ - members: vector<Member*>     │
        │ - libraryName: string          │
        ├────────────────────────────────┤
        │ + addBook()                    │
        │ + borrowBook()                 │
        │ + returnBook()                 │
        │ + displayBooks()               │
        │ + registerMember()             │
        │ + findMemberById()             │
        └────────────────────────────────┘
```

### 4. BookRepository (Composition)
```
┌─────────────────────────────────────┐
│        BookRepository               │
├─────────────────────────────────────┤
│ - allBooks: vector<Book*>           │
│ - bookAvailability: map<string,bool>│
├─────────────────────────────────────┤
│ + addBook(Book*): bool              │
│ + findBookByIsbn(string): Book*     │
│ + isBookAvailable(string): bool     │
│ + markAsBorrowed(string): bool      │
│ + markAsReturned(string): bool      │
│ + displayAllBooks()                 │
└─────────────────────────────────────┘
```

## How Classes Relate to Each Other

### Composition (Strong Ownership)
```
MyLibrary ◆────── BookRepository
         (owns)
```
- MyLibrary owns the BookRepository
- When MyLibrary gets destroyed, so does BookRepository
- Strong "has-a" relationship - they're tied together

### Aggregation (Weaker Ownership)
```
MyLibrary ◇────── Member*
         (manages)
```
- MyLibrary manages members but could exist without them
- Members are stored as pointers

### Association (Temporary Links)
```
Member ────────> Book
      (borrows)
```
- Members link to Books when borrowing
- It's temporary - just while they have the book
- No ownership, just pointing to it

### 4. Inheritance
```
        Member
          △
          │
    ┌─────┴─────┐
    │           │
RegularMember PremiumMember
```
- "is-a" relationship
- Code reuse through inheritance
- Polymorphic behavior

## Design Principles I Used

### SOLID Principles (The Big 5)

**1. Single Responsibility** - Each class does one thing
- Book → just handles book data
- BookRepository → manages the book collection
- Member → deals with borrowing
- MyLibrary → coordinates everything

**2. Open/Closed** - Open for extension, closed for modification
- Want to add a new member type? Just extend Member
- No need to change existing code
- Example: Could easily add StudentMember or FacultyMember

**3. Liskov Substitution** - Subclasses should work like their parent
- You can use RegularMember or PremiumMember anywhere that expects Member
- Polymorphism makes this work smoothly

**4. Interface Segregation** - Keep interfaces focused
- AbstractLibrary only has the methods you actually need
- No bloated interfaces with stuff you won't use

**5. Dependency Inversion** - Depend on abstractions
- MyLibrary implements AbstractLibrary interface
- Makes it easier to swap implementations later

## How Data Flows

### What Happens When Someone Borrows a Book
```
1. User Request
   ↓
2. MyLibrary.borrowBook(isbn, member)
   ↓
3. Check if book exists
   ├─→ BookRepository.findBookByIsbn(isbn)
   ↓
4. Check if book available
   ├─→ BookRepository.isBookAvailable(isbn)
   ↓
5. Check if member can borrow more
   ├─→ Member.canBorrowMore()
   ↓
6. Process borrowing
   ├─→ Member.borrowBook(book)
   ├─→ BookRepository.markAsBorrowed(isbn)
   ↓
7. Return success/failure
```

### Returning a Book Flow
```
1. User Request
   ↓
2. MyLibrary.returnBook(isbn, member)
   ↓
3. Verify book exists
   ├─→ BookRepository.findBookByIsbn(isbn)
   ↓
4. Member returns book
   ├─→ Member.returnBook(isbn)
   ↓
5. Update availability
   ├─→ BookRepository.markAsReturned(isbn)
   ↓
6. Return success/failure
```

## Error Handling Strategy

```
┌─────────────────────────────────────┐
│        Input Validation Layer       │
│  (main.cpp - user input checks)    │
└──────────────┬──────────────────────┘
               ↓
┌─────────────────────────────────────┐
│      Business Logic Layer           │
│  (MyLibrary - operation validation) │
│  - Check duplicates                 │
│  - Verify availability              │
│  - Enforce rules                    │
└──────────────┬──────────────────────┘
               ↓
┌─────────────────────────────────────┐
│        Data Layer                   │
│  (BookRepository, Member)           │
│  - Data integrity checks            │
│  - State management                 │
└─────────────────────────────────────┘
```

**How errors are handled:**
- Functions return true/false for success/failure
- Error messages are clear and helpful
- If something fails, clean up memory properly
- Check validity at multiple points (input, business logic, data)

## Memory Management (Who Owns What)

```
Ownership Model:

MyLibrary owns:
  ├─► BookRepository (composition)
  │     └─► Books (owns lifetime)
  └─► Members (manages lifetime)

Temporary References:
  Member ──→ Book (during borrowing)
             (no ownership)
```

**Object Lifecycle:**
1. Create MyLibrary → it creates its BookRepository
2. Add books → BookRepository owns them
3. Register members → MyLibrary owns them
4. When borrowing → Member just points to the book
5. When MyLibrary is destroyed → everything gets cleaned up properly

## What Could Be Added Later

### Future Extensions (Pretty Easy to Implement):
1. **New Member Types**
   ```cpp
   class StudentMember : public Member {
       // 4 books, discounted fees
   };
   ```

2. **New Library Operations**
   ```cpp
   class MyLibrary : public AbstractLibrary {
       void reserveBook(isbn, member);
       void renewBook(isbn, member);
   };
   ```

3. **Search Capabilities**
   ```cpp
   class BookRepository {
       vector<Book*> searchByTitle(string);
       vector<Book*> searchByAuthor(string);
   };
   ```

4. **Persistence**
   ```cpp
   class LibraryPersistence {
       void saveToFile(MyLibrary*);
       MyLibrary* loadFromFile(string);
   };
   ```

## Testing Architecture

```
Unit Tests:
├─ Book (encapsulation tests)
├─ Member (borrowing logic)
├─ BookRepository (collection management)
└─ MyLibrary (integration)

Integration Tests:
├─ Full borrowing workflow
├─ Error scenarios
└─ Edge cases

Test Files:
└─ test_errors.cpp (comprehensive validation)
```

## Summary

This design covers all the important OOP concepts:
- **Encapsulation** - data is private, accessed through methods
- **Inheritance** - Member → RegularMember/PremiumMember
- **Polymorphism** - virtual functions let subclasses override behavior
- **Abstraction** - AbstractLibrary defines the interface
- **Composition** - MyLibrary owns BookRepository
- **Association** - Members link to Books temporarily
- **Error Handling** - validates at multiple levels
- **Memory Safety** - clear ownership, no leaks
- **SOLID Principles** - all five applied
- **Extensibility** - easy to add features

The architecture is clean, organized, and should be easy to maintain or extend in the future.
