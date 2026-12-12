#ifndef STATIONERY_ITEM_H
#define STATIONERY_ITEM_H
#include "Product.h"
#include <memory>
#include <string>

using namespace std;

class StationeryItem : public Product
{
private:
    string brand_;

public:
    StationeryItem();
    StationeryItem(int id, const string &title, const string &brand,
                   double price, int stock, int supplierId);
    StationeryItem(const StationeryItem &other);
    ~StationeryItem() override;
    string category() const override;
    string extraDetail() const override;
    string typeCode() const override;
    unique_ptr<Product> clone() const override;
    string toRecord() const override;
};
#endif
