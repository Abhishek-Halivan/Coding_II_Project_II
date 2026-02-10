#include "RegularMember.h"
#include <iostream>

// regular members max out at 3 books
RegularMember::RegularMember(const std::string& memberName, int id)
    : Member(memberName, id, 3) {
}

void RegularMember::displayInfo() const {
    std::cout << "=== Regular Member ===" << std::endl;
    Member::displayInfo();
}
