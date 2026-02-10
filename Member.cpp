#include "Member.h"
#include <iostream>
#include <algorithm>

Member::Member(const std::string& memberName, int id, int maxBooks)
    : name(memberName), memberId(id), maxBooksAllowed(maxBooks) {
}

Member::~Member() {
    // we don't own the Book objects, just pointing to them
    // so nothing to delete here
}

std::string Member::getName() const {
    return name;
}

int Member::getMemberId() const {
    return memberId;
}

int Member::getMaxBooksAllowed() const {
    return maxBooksAllowed;
}

int Member::getCurrentBooksCount() const {
    return borrowedBooks.size();
}

bool Member::canBorrowMore() const {
    return static_cast<int>(borrowedBooks.size()) < maxBooksAllowed;
}

bool Member::borrowBook(Book* book) {
    if (!canBorrowMore()) {
        std::cout << "Sorry " << name << ", you've already borrowed the maximum number of books!" << std::endl;
        return false;
    }
    
    // make sure they don't already have this book
    auto it = std::find_if(borrowedBooks.begin(), borrowedBooks.end(),
        [&book](Book* b) { return b->getIsbn() == book->getIsbn(); });
    
    if (it != borrowedBooks.end()) {
        std::cout << "Error: " << name << " already has this book!" << std::endl;
        std::cout << "Can't borrow the same book twice." << std::endl;
        return false;
    }
    
    borrowedBooks.push_back(book);
    std::cout << name << " borrowed: " << book->getTitle() << std::endl;
    return true;
}

bool Member::returnBook(const std::string& isbn) {
    // Find the book with matching ISBN
    auto it = std::find_if(borrowedBooks.begin(), borrowedBooks.end(),
        [&isbn](Book* b) { return b->getIsbn() == isbn; });
    
    if (it != borrowedBooks.end()) {
        std::cout << name << " returned: " << (*it)->getTitle() << std::endl;
        borrowedBooks.erase(it);
        return true;
    }
    
    std::cout << "Book with ISBN " << isbn << " not found in " << name << "'s borrowed books." << std::endl;
    return false;
}

void Member::displayInfo() const {
    std::cout << "Member: " << name << " (ID: " << memberId << ")" << std::endl;
    std::cout << "Books borrowed: " << borrowedBooks.size() << "/" << maxBooksAllowed << std::endl;
    
    if (!borrowedBooks.empty()) {
        std::cout << "Currently borrowed books:" << std::endl;
        for (const auto& book : borrowedBooks) {
            std::cout << "  - " << book->getTitle() << std::endl;
        }
    }
}

const std::vector<Book*>& Member::getBorrowedBooks() const {
    return borrowedBooks;
}
