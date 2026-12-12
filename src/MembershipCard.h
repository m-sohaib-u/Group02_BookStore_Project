#ifndef MEMBERSHIP_CARD_H
#define MEMBERSHIP_CARD_H
#include <string>
using namespace std;

class MembershipCard
{
private:
    int memberId_;
    string name_;
    double discountPercent_;
    bool active_;

public:
    MembershipCard();
    MembershipCard(int memberId, const string &name, double discountPercent, bool active = true);
    int getMemberId() const;
    const string &getName() const;
    double getDiscountRate() const;
    double getDiscountPercent() const;
    bool isActive() const;
    string toRecord() const;
};
#endif
