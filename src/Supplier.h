#ifndef SUPPLIER_H
#define SUPPLIER_H
#include <string>
using namespace std;

class Supplier
{
private:
    int id_;
    string name_;
    string phone_;
    double payableBalance_;

public:
    Supplier();
    Supplier(int id, const string &name, const string &phone, double payableBalance = 0.0);
    int getId() const;
    const string &getName() const;
    const string &getPhone() const;
    double getPayableBalance() const;
    void addPayable(double amount);
    void makePayment(double amount);
    string toRecord() const;
};
#endif
