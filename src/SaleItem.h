#ifndef SALE_ITEM_H
#define SALE_ITEM_H
#include <string>
using namespace std;

class SaleItem
{
private:
    int productId_;
    string title_;
    double unitPrice_;
    int quantity_;

public:
    SaleItem();
    SaleItem(int productId, const string &title, double unitPrice, int quantity);
    int getProductId() const;
    const string &getTitle() const;
    double getUnitPrice() const;
    int getQuantity() const;
    double subtotal() const;
    string toRecord() const;
};
#endif
