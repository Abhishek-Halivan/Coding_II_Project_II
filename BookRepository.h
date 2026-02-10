#ifndef BOOK_REPOSITORY_H
#define BOOK_REPOSITORY_H

#include <vector>
#include <map>
#include "Book.h"

// this class manages all the books
// keeps track of what's available and what's borrowed
class BookRepository {
private:
    std::vector<Book*> allBooks;
    std::map<std::string, bool> bookAvailability;  // ISBN -> available?
    
public:
    BookRepository();
    ~BookRepository();
    
    bool addBook(Book* book);
    Book* findBookByIsbn(const std::string& isbn);
    bool isBookAvailable(const std::string& isbn) const;
    bool markAsBorrowed(const std::string& isbn);
    bool markAsReturned(const std::string& isbn);
    const std::vector<Book*>& getAllBooks() const;
    void displayAllBooks() const;
};

#endif
