#ifndef REGULAR_MEMBER_H
#define REGULAR_MEMBER_H

#include "Member.h"

// Regular members can borrow up to 3 books
class RegularMember : public Member {
public:
    RegularMember(const std::string& memberName, int id);
    
    void displayInfo() const override;
};

#endif
