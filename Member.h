#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>
#include "Book.h"

// Base class for library members
// RegularMember and PremiumMember will inherit from this
class Member {
protected:
    std::string name;
    int memberId;
    std::vector<Book*> borrowedBooks;  // books they currently have
    int maxBooksAllowed;  // depends on member type
    
public:
    Member(const std::string& memberName, int id, int maxBooks);
    
    // destructor - important for inheritance
    virtual ~Member();
    
    // basic getters
    std::string getName() const;
    int getMemberId() const;
    int getMaxBooksAllowed() const;
    int getCurrentBooksCount() const;
    
    // check if they can borrow more
    bool canBorrowMore() const;
    
    virtual bool borrowBook(Book* book);
    virtual bool returnBook(const std::string& isbn);
    
    virtual void displayInfo() const;
    
    const std::vector<Book*>& getBorrowedBooks() const;
};

#endif
