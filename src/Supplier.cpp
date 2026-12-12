#include "Supplier.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

Supplier::Supplier() : id_(0), name_(""), phone_(""), payableBalance_(0.0) {}
Supplier::Supplier(int id, const string &name, const string &phone, double payableBalance)
    : id_(id), name_(name), phone_(phone), payableBalance_(payableBalance)
{
    if (id <= 0 || name.empty() || payableBalance < 0.0)
        throw StoreException("Invalid supplier details.");
}
int Supplier::getId() const { return id_; }
const string &Supplier::getName() const { return name_; }
const string &Supplier::getPhone() const { return phone_; }
double Supplier::getPayableBalance() const { return payableBalance_; }
void Supplier::addPayable(double amount)
{
    if (amount < 0.0)
        throw StoreException("Invalid payable amount.");
    payableBalance_ += amount;
}
void Supplier::makePayment(double amount)
{
    if (amount <= 0.0 || amount > payableBalance_)
        throw StoreException("Payment must be positive and cannot exceed supplier balance.");
    payableBalance_ -= amount;
}
string Supplier::toRecord() const
{
    ostringstream out;
    out << id_ << '|' << name_ << '|' << phone_ << '|' << payableBalance_;
    return out.str();
}
