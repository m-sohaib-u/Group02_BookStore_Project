#include "PurchaseOrder.h"
#include "StoreException.h"
#include <sstream>
using namespace std;

int PurchaseOrder::nextId_ = 5000;
PurchaseOrder::PurchaseOrder() : id_(nextId_++), supplierId_(0), date_(""), received_(false) {}
PurchaseOrder::PurchaseOrder(int supplierId, const string &date)
    : id_(nextId_++), supplierId_(supplierId), date_(date), received_(false)
{
    if (supplierId <= 0 || date.empty())
        throw StoreException("Invalid purchase order header.");
}
PurchaseOrder::PurchaseOrder(int id, int supplierId, const string &date, bool received,
                             const vector<PurchaseOrderLine> &lines)
    : id_(id), supplierId_(supplierId), date_(date), received_(received), lines_(lines)
{
    if (id <= 0 || supplierId <= 0 || date.empty())
        throw StoreException("Invalid saved purchase order.");
    if (id >= nextId_)
        nextId_ = id + 1;
}
int PurchaseOrder::getId() const { return id_; }
int PurchaseOrder::getSupplierId() const { return supplierId_; }
const string &PurchaseOrder::getDate() const { return date_; }
bool PurchaseOrder::isReceived() const { return received_; }
const vector<PurchaseOrderLine> &PurchaseOrder::getLines() const { return lines_; }
void PurchaseOrder::addLine(const PurchaseOrderLine &line)
{
    if (received_)
        throw StoreException("Cannot edit a received purchase order.");
    lines_.push_back(line);
}
void PurchaseOrder::markReceived()
{
    if (received_)
        throw StoreException("Purchase order has already been received.");
    if (lines_.empty())
        throw StoreException("Cannot receive an empty purchase order.");
    received_ = true;
}
double PurchaseOrder::total() const
{
    double amount = 0.0;
    for (const auto &line : lines_)
        amount += line.lineTotal();
    return amount;
}
string PurchaseOrder::toRecord() const
{
    ostringstream out;
    out << id_ << '|' << supplierId_ << '|' << date_ << '|' << (received_ ? 1 : 0) << '|';
    for (size_t i = 0; i < lines_.size(); ++i)
    {
        if (i)
            out << ';';
        out << lines_[i].toRecord();
    }
    return out.str();
}
