#ifndef SUPPLIER_PAYMENT_H
#define SUPPLIER_PAYMENT_H
#include <string>
using namespace std;

class SupplierPayment
{
private:
    int id_;
    int supplierId_;
    string date_;
    double amount_;
    string note_;
    static int nextId_;

public:
    SupplierPayment();
    SupplierPayment(int supplierId, const string &date, double amount, const string &note);
    SupplierPayment(int id, int supplierId, const string &date, double amount, const string &note);
    int getId() const;
    int getSupplierId() const;
    double getAmount() const;
    string toRecord() const;
};
#endif
