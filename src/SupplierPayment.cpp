#include "SupplierPayment.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

int SupplierPayment::nextId_ = 9000;
SupplierPayment::SupplierPayment() : id_(nextId_++), supplierId_(0), date_(""), amount_(0.0), note_("") {}
SupplierPayment::SupplierPayment(int supplierId, const string &date, double amount, const string &note)
    : id_(nextId_++), supplierId_(supplierId), date_(date), amount_(amount), note_(note)
{
    if (supplierId <= 0 || date.empty() || amount <= 0.0)
        throw StoreException("Invalid supplier payment.");
}
SupplierPayment::SupplierPayment(int id, int supplierId, const string &date, double amount, const string &note)
    : id_(id), supplierId_(supplierId), date_(date), amount_(amount), note_(note)
{
    if (id <= 0 || supplierId <= 0 || date.empty() || amount <= 0.0)
        throw StoreException("Invalid saved supplier payment.");
    if (id >= nextId_)
        nextId_ = id + 1;
}
int SupplierPayment::getId() const { return id_; }
int SupplierPayment::getSupplierId() const { return supplierId_; }
double SupplierPayment::getAmount() const { return amount_; }
string SupplierPayment::toRecord() const
{
    ostringstream out;
    out << id_ << '|' << supplierId_ << '|' << date_ << '|' << amount_ << '|' << note_;
    return out.str();
}
