#ifndef BOOK_H
#define BOOK_H

#include <string>

// Book class - pretty straightforward
// Keeping all the book info private so nobody messes with it directly
class Book {
private:
    std::string title;
    std::string author;
    std::string isbn;  // the unique code every book has
    
public:
    // Constructor to set up a book
    Book(const std::string& bookTitle, const std::string& bookAuthor, const std::string& bookIsbn);
    
    // Getters
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getIsbn() const;
    
    // Setters (in case we need to update anything)
    void setTitle(const std::string& newTitle);
    void setAuthor(const std::string& newAuthor);
    void setIsbn(const std::string& newIsbn);
    
    // prints out the book info
    void displayInfo() const;
};

#endif
