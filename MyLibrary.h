#ifndef MY_LIBRARY_H
#define MY_LIBRARY_H

#include "AbstractLibrary.h"
#include "BookRepository.h"
#include <vector>
#include <string>

// concrete library implementation
class MyLibrary : public AbstractLibrary {
private:
    BookRepository bookRepo;  // composition - library has a book repo
    std::vector<Member*> registeredMembers;
    std::string libraryName;
    
public:
    MyLibrary(const std::string& name);
    ~MyLibrary();
    
    // implementing abstract methods
    bool addBook(Book* book) override;
    bool borrowBook(const std::string& isbn, Member* member) override;
    bool returnBook(const std::string& isbn, Member* member) override;
    void displayBooks() const override;
    
    // other methods
    bool registerMember(Member* member);
    void displayMembers() const;
    Member* findMemberById(int memberId);
    std::string getLibraryName() const;
};

#endif
