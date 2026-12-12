#include "StationeryItem.h"
#include <sstream>
using namespace std;

StationeryItem::StationeryItem() : Product(), brand_("Generic") {}
StationeryItem::StationeryItem(int id, const string &title, const string &brand,
                               double price, int stock, int supplierId)
    : Product(id, title, price, stock, supplierId), brand_(brand) {}
StationeryItem::StationeryItem(const StationeryItem &other) : Product(other), brand_(other.brand_) {}
StationeryItem::~StationeryItem() = default;
string StationeryItem::category() const { return "Stationery"; }
string StationeryItem::extraDetail() const { return brand_; }
string StationeryItem::typeCode() const { return "S"; }
unique_ptr<Product> StationeryItem::clone() const { return make_unique<StationeryItem>(*this); }
string StationeryItem::toRecord() const
{
    ostringstream out;
    out << typeCode() << '|' << getId() << '|' << getTitle() << '|' << brand_ << "|Office|"
        << getPrice() << '|' << getStock() << '|' << getSupplierId();
    return out.str();
}
