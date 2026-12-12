#include "SaleItem.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

SaleItem::SaleItem() : productId_(0), title_(""), unitPrice_(0.0), quantity_(0) {}
SaleItem::SaleItem(int productId, const string &title, double unitPrice, int quantity)
    : productId_(productId), title_(title), unitPrice_(unitPrice), quantity_(quantity)
{
    if (productId <= 0 || title.empty() || unitPrice < 0.0 || quantity <= 0)
        throw StoreException("Invalid sale item.");
}
int SaleItem::getProductId() const { return productId_; }
const string &SaleItem::getTitle() const { return title_; }
double SaleItem::getUnitPrice() const { return unitPrice_; }
int SaleItem::getQuantity() const { return quantity_; }
double SaleItem::subtotal() const { return unitPrice_ * quantity_; }
string SaleItem::toRecord() const
{
    ostringstream out;
    out << productId_ << ',' << quantity_ << ',' << unitPrice_ << ',' << title_;
    return out.str();
}
