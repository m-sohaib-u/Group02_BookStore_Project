#include "SalesReturn.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

int SalesReturn::nextId_ = 8000;
SalesReturn::SalesReturn() : id_(nextId_++), saleId_(0), date_(""), amount_(0.0) {}
SalesReturn::SalesReturn(int saleId, const string &date, double amount)
    : id_(nextId_++), saleId_(saleId), date_(date), amount_(amount)
{
    if (saleId <= 0 || date.empty() || amount < 0.0)
        throw StoreException("Invalid sales return.");
}
SalesReturn::SalesReturn(int id, int saleId, const string &date, double amount)
    : id_(id), saleId_(saleId), date_(date), amount_(amount)
{
    if (id <= 0 || saleId <= 0 || date.empty() || amount < 0.0)
        throw StoreException("Invalid saved sales return.");
    if (id >= nextId_)
        nextId_ = id + 1;
}
int SalesReturn::getId() const { return id_; }
int SalesReturn::getSaleId() const { return saleId_; }
const string &SalesReturn::getDate() const { return date_; }
double SalesReturn::getAmount() const { return amount_; }
string SalesReturn::toRecord() const
{
    ostringstream out;
    out << id_ << '|' << saleId_ << '|' << date_ << '|' << amount_;
    return out.str();
}
