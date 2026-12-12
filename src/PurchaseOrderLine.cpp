#include "PurchaseOrderLine.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

PurchaseOrderLine::PurchaseOrderLine() : productId_(0), quantity_(0), unitCost_(0.0) {}
PurchaseOrderLine::PurchaseOrderLine(int productId, int quantity, double unitCost)
    : productId_(productId), quantity_(quantity), unitCost_(unitCost)
{
    if (productId <= 0 || quantity <= 0 || unitCost < 0.0)
        throw StoreException("Invalid purchase order line.");
}
int PurchaseOrderLine::getProductId() const { return productId_; }
int PurchaseOrderLine::getQuantity() const { return quantity_; }
double PurchaseOrderLine::getUnitCost() const { return unitCost_; }
double PurchaseOrderLine::lineTotal() const { return quantity_ * unitCost_; }
string PurchaseOrderLine::toRecord() const
{
    ostringstream out;
    out << productId_ << ',' << quantity_ << ',' << unitCost_;
    return out.str();
}
