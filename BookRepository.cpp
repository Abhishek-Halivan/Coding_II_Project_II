#include "BookRepository.h"
#include <iostream>
#include <algorithm>

BookRepository::BookRepository() {
}

BookRepository::~BookRepository() {
    // clean up memory
    for (Book* book : allBooks) {
        delete book;
    }
    allBooks.clear();
}

bool BookRepository::addBook(Book* book) {
    // check for duplicate ISBN
    if (findBookByIsbn(book->getIsbn()) != nullptr) {
        std::cout << "Error: A book with ISBN " << book->getIsbn() << " already exists!" << std::endl;
        std::cout << "Each book needs a unique ISBN." << std::endl;
        return false;
    }
    
    allBooks.push_back(book);
    bookAvailability[book->getIsbn()] = true;  // available by default
    std::cout << "Added: " << book->getTitle() << std::endl;
    return true;
}

Book* BookRepository::findBookByIsbn(const std::string& isbn) {
    auto it = std::find_if(allBooks.begin(), allBooks.end(),
        [&isbn](Book* b) { return b->getIsbn() == isbn; });
    
    if (it != allBooks.end()) {
        return *it;
    }
    return nullptr;
}

bool BookRepository::isBookAvailable(const std::string& isbn) const {
    auto it = bookAvailability.find(isbn);
    if (it != bookAvailability.end()) {
        return it->second;
    }
    return false;
}

bool BookRepository::markAsBorrowed(const std::string& isbn) {
    if (isBookAvailable(isbn)) {
        bookAvailability[isbn] = false;
        return true;
    }
    return false;
}

bool BookRepository::markAsReturned(const std::string& isbn) {
    auto it = bookAvailability.find(isbn);
    if (it != bookAvailability.end()) {
        bookAvailability[isbn] = true;
        return true;
    }
    return false;
}

const std::vector<Book*>& BookRepository::getAllBooks() const {
    return allBooks;
}

void BookRepository::displayAllBooks() const {
    std::cout << "\n=== Library Book Collection ===" << std::endl;
    if (allBooks.empty()) {
        std::cout << "No books in the library yet." << std::endl;
        return;
    }
    
    for (const auto& book : allBooks) {
        std::cout << "\nTitle: " << book->getTitle() << std::endl;
        std::cout << "Author: " << book->getAuthor() << std::endl;
        std::cout << "ISBN: " << book->getIsbn() << std::endl;
        
        // Check availability
        auto it = bookAvailability.find(book->getIsbn());
        if (it != bookAvailability.end() && it->second) {
            std::cout << "Status: Available" << std::endl;
        } else {
            std::cout << "Status: Currently borrowed" << std::endl;
        }
    }
    std::cout << std::endl;
}
