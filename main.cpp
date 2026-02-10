#include <iostream>
#include <limits>
#include "MyLibrary.h"
#include "RegularMember.h"
#include "PremiumMember.h"

// helper to clear input
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// trim whitespace
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

// check if input is valid
bool isValidInput(const std::string& input) {
    return !trim(input).empty();
}

// basic ISBN validation
bool isValidISBN(const std::string& isbn) {
    std::string trimmedIsbn = trim(isbn);
    // just checking length is reasonable (ISBN-10 or ISBN-13)
    return !trimmedIsbn.empty() && trimmedIsbn.length() >= 10 && trimmedIsbn.length() <= 17;
}

// Display the main menu
void displayMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Library System - Main Menu" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Add a new book" << std::endl;
    std::cout << "2. Register a new member" << std::endl;
    std::cout << "3. Borrow a book" << std::endl;
    std::cout << "4. Return a book" << std::endl;
    std::cout << "5. Display all books" << std::endl;
    std::cout << "6. Display all members" << std::endl;
    std::cout << "7. Run demo again" << std::endl;
    std::cout << "8. Exit system" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Enter your choice (1-8): ";
}

// Run the demo
void runDemo(MyLibrary& library) {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Demo Mode" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    std::cout << "\n--- Adding Books to Library ---" << std::endl;
    // Add some books - note: library will own these through BookRepository
    library.addBook(new Book("The Great Gatsby", "F. Scott Fitzgerald", "978-0743273565"));
    library.addBook(new Book("To Kill a Mockingbird", "Harper Lee", "978-0061120084"));
    library.addBook(new Book("1984", "George Orwell", "978-0451524935"));
    library.addBook(new Book("Pride and Prejudice", "Jane Austen", "978-0141439518"));
    library.addBook(new Book("The Catcher in the Rye", "J.D. Salinger", "978-0316769174"));
    
    std::cout << "\n--- Registering Members ---" << std::endl;
    // Register some members - library will own these
    RegularMember* scarlett = new RegularMember("Scarlett Johansson", 1001);
    PremiumMember* leo = new PremiumMember("Leonardo DiCaprio", 1002);
    RegularMember* ryan = new RegularMember("Ryan Reynolds", 1003);
    
    library.registerMember(scarlett);
    library.registerMember(leo);
    library.registerMember(ryan);
    
    // Display all books
    library.displayBooks();
    
    std::cout << "\n--- Testing Borrowing ---" << std::endl;
    // Scarlett (regular) borrows some books
    library.borrowBook("978-0743273565", scarlett);  // The Great Gatsby
    library.borrowBook("978-0061120084", scarlett);  // To Kill a Mockingbird
    library.borrowBook("978-0451524935", scarlett);  // 1984
    
    // Try to borrow a 4th book - should fail (regular members max 3)
    std::cout << "\nScarlett tries to borrow a 4th book:" << std::endl;
    library.borrowBook("978-0141439518", scarlett);  // Should fail
    
    std::cout << "\n--- Leo (Premium Member) Borrowing ---" << std::endl;
    // Leo (premium) can borrow more
    library.borrowBook("978-0141439518", leo);  // Pride and Prejudice
    library.borrowBook("978-0316769174", leo);  // The Catcher in the Rye
    
    std::cout << "\n--- Trying to Borrow Already Borrowed Book ---" << std::endl;
    // Ryan tries to borrow a book that Scarlett has
    library.borrowBook("978-0743273565", ryan);  // Should fail - already borrowed
    
    // Display member information
    library.displayMembers();
    
    std::cout << "\n--- Testing Returns ---" << std::endl;
    // Scarlett returns a book
    library.returnBook("978-0743273565", scarlett);
    
    // Now Ryan can borrow it
    std::cout << "\nRyan tries again after Scarlett returned:" << std::endl;
    library.borrowBook("978-0743273565", ryan);
    
    // Display updated info
    library.displayMembers();
    
    // Display all books with availability
    library.displayBooks();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Demo Complete!" << std::endl;
    std::cout << "========================================" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Library Management System" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Create our library
    MyLibrary library("City Central Library");
    
    // Run initial demo
    runDemo(library);
    
    // Interactive menu loop
    bool running = true;
    while (running) {
        displayMenu();
        
        int choice;
        std::cin >> choice;
        
        // Handle invalid input
        if (std::cin.fail()) {
            std::cout << "\nInvalid input! Please enter a number between 1 and 8." << std::endl;
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer();
        
        switch (choice) {
            case 1: {
                // Add a new book
                std::cout << "\n--- Add New Book ---" << std::endl;
                std::string title, author, isbn;
                
                std::cout << "Enter book title: ";
                std::getline(std::cin, title);
                if (!isValidInput(title)) {
                    std::cout << "Error: Book title cannot be empty!" << std::endl;
                    break;
                }
                
                std::cout << "Enter author name: ";
                std::getline(std::cin, author);
                if (!isValidInput(author)) {
                    std::cout << "Error: Author name cannot be empty!" << std::endl;
                    break;
                }
                
                std::cout << "Enter ISBN: ";
                std::getline(std::cin, isbn);
                if (!isValidISBN(isbn)) {
                    std::cout << "Error: Invalid ISBN! ISBN should be 10-13 digits (with optional hyphens)." << std::endl;
                    break;
                }
                
                Book* newBook = new Book(trim(title), trim(author), trim(isbn));
                if (!library.addBook(newBook)) {
                    // If adding failed (duplicate ISBN), delete the book to prevent memory leak
                    delete newBook;
                } else {
                    std::cout << "Book added successfully!" << std::endl;
                }
                break;
            }
            
            case 2: {
                // Register a new member
                std::cout << "\n--- Register New Member ---" << std::endl;
                std::string name;
                int id, memberType;
                
                std::cout << "Enter member name: ";
                std::getline(std::cin, name);
                if (!isValidInput(name)) {
                    std::cout << "Error: Member name cannot be empty!" << std::endl;
                    break;
                }
                
                std::cout << "Enter member ID: ";
                std::cin >> id;
                
                if (std::cin.fail() || id <= 0) {
                    std::cout << "Error: Member ID must be a positive number!" << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                std::cout << "Select member type:" << std::endl;
                std::cout << "  1. Regular Member (max 3 books)" << std::endl;
                std::cout << "  2. Premium Member (max 5 books)" << std::endl;
                std::cout << "Enter choice (1 or 2): ";
                std::cin >> memberType;
                clearInputBuffer();
                
                Member* newMember = nullptr;
                if (memberType == 1) {
                    newMember = new RegularMember(trim(name), id);
                } else if (memberType == 2) {
                    newMember = new PremiumMember(trim(name), id);
                } else {
                    std::cout << "Invalid member type! Defaulting to Regular Member." << std::endl;
                    newMember = new RegularMember(trim(name), id);
                }
                
                if (!library.registerMember(newMember)) {
                    // If registration failed (duplicate ID), delete the member
                    delete newMember;
                }
                break;
            }
            
            case 3: {
                // Borrow a book
                std::cout << "\n--- Borrow Book ---" << std::endl;
                std::string isbn;
                int memberId;
                
                std::cout << "Enter member ID: ";
                std::cin >> memberId;
                
                if (std::cin.fail()) {
                    std::cout << "Error: Invalid member ID!" << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                Member* member = library.findMemberById(memberId);
                if (member == nullptr) {
                    std::cout << "Member with ID " << memberId << " not found!" << std::endl;
                    break;
                }
                
                std::cout << "Enter book ISBN to borrow: ";
                std::getline(std::cin, isbn);
                if (!isValidInput(isbn)) {
                    std::cout << "Error: ISBN cannot be empty!" << std::endl;
                    break;
                }
                
                library.borrowBook(trim(isbn), member);
                break;
            }
            
            case 4: {
                // Return a book
                std::cout << "\n--- Return Book ---" << std::endl;
                std::string isbn;
                int memberId;
                
                std::cout << "Enter member ID: ";
                std::cin >> memberId;
                
                if (std::cin.fail()) {
                    std::cout << "Error: Invalid member ID!" << std::endl;
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                
                Member* member = library.findMemberById(memberId);
                if (member == nullptr) {
                    std::cout << "Member with ID " << memberId << " not found!" << std::endl;
                    break;
                }
                
                std::cout << "Enter book ISBN to return: ";
                std::getline(std::cin, isbn);
                if (!isValidInput(isbn)) {
                    std::cout << "Error: ISBN cannot be empty!" << std::endl;
                    break;
                }
                
                library.returnBook(trim(isbn), member);
                break;
            }
            
            case 5: {
                // Display all books
                library.displayBooks();
                break;
            }
            
            case 6: {
                // Display all members
                library.displayMembers();
                break;
            }
            
            case 7: {
                // Run demo again
                runDemo(library);
                break;
            }
            
            case 8: {
                // Exit
                std::cout << "\nThank you for using " << library.getLibraryName() << "!" << std::endl;
                std::cout << "Closing Library Management System..." << std::endl;
                std::cout << "Goodbye!\n" << std::endl;
                running = false;
                break;
            }
            
            default:
                std::cout << "\nInvalid choice! Please select a number between 1 and 8." << std::endl;
                break;
        }
    }
    
    return 0;
}
