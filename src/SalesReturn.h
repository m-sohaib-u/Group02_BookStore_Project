#ifndef SALES_RETURN_H
#define SALES_RETURN_H
#include <string>
using namespace std;

class SalesReturn
{
private:
    int id_;
    int saleId_;
    string date_;
    double amount_;
    static int nextId_;

public:
    SalesReturn();
    SalesReturn(int saleId, const string &date, double amount);
    SalesReturn(int id, int saleId, const string &date, double amount);
    int getId() const;
    int getSaleId() const;
    const string &getDate() const;
    double getAmount() const;
    string toRecord() const;
};
#endif
