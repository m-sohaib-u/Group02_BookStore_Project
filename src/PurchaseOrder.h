#ifndef PURCHASE_ORDER_H
#define PURCHASE_ORDER_H
#include "PurchaseOrderLine.h"
#include <string>
#include <vector>
using namespace std;

class PurchaseOrder
{
private:
    int id_;
    int supplierId_;
    string date_;
    bool received_;
    vector<PurchaseOrderLine> lines_; // composition: a PO owns its order lines
    static int nextId_;

public:
    PurchaseOrder();
    PurchaseOrder(int supplierId, const string &date);
    PurchaseOrder(int id, int supplierId, const string &date, bool received,
                  const vector<PurchaseOrderLine> &lines);
    int getId() const;
    int getSupplierId() const;
    const string &getDate() const;
    bool isReceived() const;
    const vector<PurchaseOrderLine> &getLines() const;
    void addLine(const PurchaseOrderLine &line);
    void markReceived();
    double total() const;
    string toRecord() const;
};
#endif
