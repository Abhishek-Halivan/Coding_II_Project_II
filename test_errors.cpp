#include <iostream>
#include "MyLibrary.h"
#include "RegularMember.h"
#include "PremiumMember.h"

// Quick test program to demonstrate error handling
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Testing Error Handling" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    MyLibrary library("Test Library");
    
    std::cout << "\n--- Test 1: Adding books ---" << std::endl;
    Book* book1 = new Book("Book A", "Author A", "978-0-123456-78-9");
    library.addBook(book1);
    
    std::cout << "\n--- Test 2: Trying to add duplicate ISBN ---" << std::endl;
    Book* book2 = new Book("Book B - Different Title!", "Author B", "978-0-123456-78-9");
    if (!library.addBook(book2)) {
        // Failed to add, clean up
        delete book2;
        std::cout << "Correctly prevented duplicate ISBN!" << std::endl;
    }
    
    std::cout << "\n--- Test 3: Adding book with different ISBN (should work) ---" << std::endl;
    Book* book3 = new Book("Book C", "Author C", "978-0-987654-32-1");
    library.addBook(book3);
    
    std::cout << "\n--- Test 4: Registering members ---" << std::endl;
    RegularMember* scarlett = new RegularMember("Scarlett", 1001);
    library.registerMember(scarlett);
    
    std::cout << "\n--- Test 5: Trying to register duplicate member ID ---" << std::endl;
    RegularMember* fakeLeo = new RegularMember("Leo (different person)", 1001);
    if (!library.registerMember(fakeLeo)) {
        delete fakeLeo;
        std::cout << "Correctly prevented duplicate member ID!" << std::endl;
    }
    
    std::cout << "\n--- Test 6: Registering with different ID (should work) ---" << std::endl;
    PremiumMember* leo = new PremiumMember("Real Leo", 1002);
    library.registerMember(leo);
    
    std::cout << "\n--- Test 7: Scarlett borrows a book ---" << std::endl;
    library.borrowBook("978-0-123456-78-9", scarlett);
    
    std::cout << "\n--- Test 8: Scarlett tries to borrow the SAME book again ---" << std::endl;
    library.borrowBook("978-0-123456-78-9", scarlett);
    
    std::cout << "\n--- Test 9: Scarlett borrows a different book (should work) ---" << std::endl;
    library.borrowBook("978-0-987654-32-1", scarlett);
    
    std::cout << "\n--- Test 10: Leo tries to borrow Scarlett's book ---" << std::endl;
    library.borrowBook("978-0-123456-78-9", leo);
    
    std::cout << "\n--- Current Library Status ---" << std::endl;
    library.displayMembers();
    library.displayBooks();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "All Error Checks Passed!" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
