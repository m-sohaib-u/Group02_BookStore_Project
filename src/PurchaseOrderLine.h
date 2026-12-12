#ifndef PURCHASE_ORDER_LINE_H
#define PURCHASE_ORDER_LINE_H
#include <string>
using namespace std;

class PurchaseOrderLine
{
private:
    int productId_;
    int quantity_;
    double unitCost_;

public:
    PurchaseOrderLine();
    PurchaseOrderLine(int productId, int quantity, double unitCost);
    int getProductId() const;
    int getQuantity() const;
    double getUnitCost() const;
    double lineTotal() const;
    string toRecord() const;
};
#endif
