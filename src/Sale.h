#ifndef SALE_H
#define SALE_H
#include "SaleItem.h"
#include <ostream>
#include <string>
#include <vector>
using namespace std;

class Sale
{
private:
    int id_;
    string date_;
    int memberId_;
    double discountRate_;
    vector<SaleItem> items_;
    static int nextId_;

public:
    Sale();
    Sale(const string &date, int memberId, double discountRate);
    Sale(int id, const string &date, int memberId, double discountRate, const vector<SaleItem> &items);
    Sale(const Sale &other);
    ~Sale();
    int getId() const;
    const string &getDate() const;
    int getMemberId() const;
    double getDiscountRate() const;
    const vector<SaleItem> &getItems() const;
    void addItem(const SaleItem &item);
    Sale &operator+=(const SaleItem &item);
    double grossTotal() const;
    double discountAmount() const;
    double netTotal() const;
    string toRecord() const;
    static Sale fromRecord(const string &record);
    friend ostream &operator<<(ostream &out, const Sale &sale);
};
#endif
