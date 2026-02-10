#ifndef ABSTRACT_LIBRARY_H
#define ABSTRACT_LIBRARY_H

#include <string>
#include "Book.h"
#include "Member.h"

// abstract base class for libraries
// any real library has to implement these methods
class AbstractLibrary {
public:
    virtual ~AbstractLibrary() {}
    
    // pure virtual functions that subclasses must implement
    virtual bool addBook(Book* book) = 0;
    virtual bool borrowBook(const std::string& isbn, Member* member) = 0;
    virtual bool returnBook(const std::string& isbn, Member* member) = 0;
    virtual void displayBooks() const = 0;
};

#endif
