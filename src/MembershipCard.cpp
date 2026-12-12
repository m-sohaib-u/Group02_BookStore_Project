#include "MembershipCard.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

MembershipCard::MembershipCard() : memberId_(0), name_(""), discountPercent_(0.0), active_(false) {}
MembershipCard::MembershipCard(int memberId, const string &name, double discountPercent, bool active)
    : memberId_(memberId), name_(name), discountPercent_(discountPercent), active_(active)
{
    if (memberId <= 0 || name.empty() || discountPercent < 0.0 || discountPercent > 30.0)
        throw StoreException("Invalid membership card details.");
}
int MembershipCard::getMemberId() const { return memberId_; }
const string &MembershipCard::getName() const { return name_; }
double MembershipCard::getDiscountRate() const { return discountPercent_ / 100.0; }
double MembershipCard::getDiscountPercent() const { return discountPercent_; }
bool MembershipCard::isActive() const { return active_; }
string MembershipCard::toRecord() const
{
    ostringstream out;
    out << memberId_ << '|' << name_ << '|' << discountPercent_ << '|' << (active_ ? 1 : 0);
    return out.str();
}
