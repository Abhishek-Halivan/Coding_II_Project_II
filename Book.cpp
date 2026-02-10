#include "Book.h"
#include <iostream>

// Setting up the book with its info
Book::Book(const std::string& bookTitle, const std::string& bookAuthor, const std::string& bookIsbn)
    : title(bookTitle), author(bookAuthor), isbn(bookIsbn) {
    // initializer list is faster than setting them in here
}

std::string Book::getTitle() const {
    return title;
}

std::string Book::getAuthor() const {
    return author;
}

std::string Book::getIsbn() const {
    return isbn;
}

void Book::setTitle(const std::string& newTitle) {
    title = newTitle;
}

void Book::setAuthor(const std::string& newAuthor) {
    author = newAuthor;
}

void Book::setIsbn(const std::string& newIsbn) {
    isbn = newIsbn;
}

// Display book information
void Book::displayInfo() const {
    std::cout << "Title: " << title << std::endl;
    std::cout << "Author: " << author << std::endl;
    std::cout << "ISBN: " << isbn << std::endl;
}
