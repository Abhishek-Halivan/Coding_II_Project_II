#ifndef PREMIUM_MEMBER_H
#define PREMIUM_MEMBER_H

#include "Member.h"

// Premium members get to borrow 5 books instead of 3
class PremiumMember : public Member {
public:
    PremiumMember(const std::string& memberName, int id);
    
    void displayInfo() const override;
};

#endif
