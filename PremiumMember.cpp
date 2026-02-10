#include "PremiumMember.h"
#include <iostream>

// premium members can borrow up to 5 books
PremiumMember::PremiumMember(const std::string& memberName, int id)
    : Member(memberName, id, 5) {
}

void PremiumMember::displayInfo() const {
    std::cout << "=== Premium Member ===" << std::endl;
    Member::displayInfo();
}
