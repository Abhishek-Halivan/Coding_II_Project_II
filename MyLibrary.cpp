#include "MyLibrary.h"
#include <iostream>
#include <algorithm>

MyLibrary::MyLibrary(const std::string& name) : libraryName(name) {
    std::cout << "Welcome to " << libraryName << "!" << std::endl;
}

MyLibrary::~MyLibrary() {
    // clean up members
    for (Member* member : registeredMembers) {
        delete member;
    }
    registeredMembers.clear();
}

bool MyLibrary::addBook(Book* book) {
    return bookRepo.addBook(book);
}

bool MyLibrary::borrowBook(const std::string& isbn, Member* member) {
    Book* book = bookRepo.findBookByIsbn(isbn);
    
    if (book == nullptr) {
        std::cout << "Sorry, we don't have a book with that ISBN." << std::endl;
        return false;
    }
    
    if (!bookRepo.isBookAvailable(isbn)) {
        std::cout << "Sorry, \"" << book->getTitle() << "\" is already borrowed." << std::endl;
        return false;
    }
    
    if (!member->canBorrowMore()) {
        std::cout << member->getName() << " has hit the borrowing limit!" << std::endl;
        return false;
    }
    
    // ok, let them borrow it
    if (member->borrowBook(book)) {
        bookRepo.markAsBorrowed(isbn);
        return true;
    }
    
    return false;
}

bool MyLibrary::returnBook(const std::string& isbn, Member* member) {
    Book* book = bookRepo.findBookByIsbn(isbn);
    
    if (book == nullptr) {
        std::cout << "Book not found." << std::endl;
        return false;
    }
    
    if (member->returnBook(isbn)) {
        bookRepo.markAsReturned(isbn);
        std::cout << "Book returned successfully." << std::endl;
        return true;
    }
    
    return false;
}

void MyLibrary::displayBooks() const {
    bookRepo.displayAllBooks();
}

bool MyLibrary::registerMember(Member* member) {
    // check for duplicate ID
    if (findMemberById(member->getMemberId()) != nullptr) {
        std::cout << "Error: Member ID " << member->getMemberId() << " already exists!" << std::endl;
        std::cout << "Each member needs a unique ID." << std::endl;
        return false;
    }
    
    registeredMembers.push_back(member);
    std::cout << "Welcome " << member->getName() << "! You're registered at " << libraryName << "." << std::endl;
    return true;
}

void MyLibrary::displayMembers() const {
    std::cout << "\n=== Registered Members at " << libraryName << " ===" << std::endl;
    
    if (registeredMembers.empty()) {
        std::cout << "No members registered yet." << std::endl;
        return;
    }
    
    for (const auto& member : registeredMembers) {
        std::cout << "\n";
        member->displayInfo();
    }
    std::cout << std::endl;
}

Member* MyLibrary::findMemberById(int memberId) {
    auto it = std::find_if(registeredMembers.begin(), registeredMembers.end(),
        [memberId](Member* m) { return m->getMemberId() == memberId; });
    
    if (it != registeredMembers.end()) {
        return *it;
    }
    
    return nullptr;
}

std::string MyLibrary::getLibraryName() const {
    return libraryName;
}
