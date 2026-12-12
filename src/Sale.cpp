#include "Sale.h"
#include "StoreException.h"
#include "Utils.h"
#include <iomanip>
#include <sstream>
using namespace std;

int Sale::nextId_ = 10000;
Sale::Sale() : id_(nextId_++), date_(""), memberId_(0), discountRate_(0.0) {}
Sale::Sale(const string &date, int memberId, double discountRate)
    : id_(nextId_++), date_(date), memberId_(memberId), discountRate_(discountRate)
{
    if (date.empty() || memberId < 0 || discountRate < 0.0 || discountRate > 0.30)
        throw StoreException("Invalid sale details.");
}
Sale::Sale(int id, const string &date, int memberId, double discountRate, const vector<SaleItem> &items)
    : id_(id), date_(date), memberId_(memberId), discountRate_(discountRate), items_(items)
{
    if (id <= 0 || date.empty() || memberId < 0 || discountRate < 0.0 || discountRate > 0.30)
        throw StoreException("Invalid saved sale.");
    if (id >= nextId_)
        nextId_ = id + 1;
}
Sale::Sale(const Sale &other) = default;
Sale::~Sale() = default;
int Sale::getId() const { return id_; }
const string &Sale::getDate() const { return date_; }
int Sale::getMemberId() const { return memberId_; }
double Sale::getDiscountRate() const { return discountRate_; }
const vector<SaleItem> &Sale::getItems() const { return items_; }
void Sale::addItem(const SaleItem &item) { items_.push_back(item); }
Sale &Sale::operator+=(const SaleItem &item)
{
    addItem(item);
    return *this;
}
double Sale::grossTotal() const
{
    double total = 0.0;
    for (const auto &item : items_)
        total += item.subtotal();
    return total;
}
double Sale::discountAmount() const { return grossTotal() * discountRate_; }
double Sale::netTotal() const { return grossTotal() - discountAmount(); }
string Sale::toRecord() const
{
    ostringstream out;
    out << id_ << '|' << date_ << '|' << memberId_ << '|' << discountRate_ << '|';
    for (size_t i = 0; i < items_.size(); ++i)
    {
        if (i)
            out << ';';
        out << items_[i].toRecord();
    }
    return out.str();
}
Sale Sale::fromRecord(const string &record)
{
    const auto fields = split(record, '|');
    if (fields.size() != 5)
        throw StoreException("Malformed sales record.");
    vector<SaleItem> items;
    if (!fields[4].empty())
    {
        for (const auto &itemText : split(fields[4], ';'))
        {
            const auto parts = split(itemText, ',');
            if (parts.size() != 4)
                throw StoreException("Malformed sale item in sales file.");
            items.emplace_back(stoi(parts[0]), parts[3], stod(parts[2]), stoi(parts[1]));
        }
    }
    return Sale(stoi(fields[0]), fields[1], stoi(fields[2]), stod(fields[3]), items);
}
ostream &operator<<(ostream &out, const Sale &sale)
{
    out << "\n========== RAX BOOKSTORE RECEIPT ==========\n"
        << "Sale ID: " << sale.id_ << "    Date: " << sale.date_ << "\n"
        << "-------------------------------------------\n";
    for (const auto &item : sale.items_)
    {
        out << left << setw(25) << item.getTitle().substr(0, 23)
            << right << setw(3) << item.getQuantity() << " x "
            << fixed << setprecision(2) << setw(8) << item.getUnitPrice()
            << " = " << setw(9) << item.subtotal() << '\n';
    }
    out << "-------------------------------------------\n"
        << "Gross:    " << fixed << setprecision(2) << sale.grossTotal() << '\n'
        << "Discount: " << sale.discountAmount() << '\n'
        << "NET TOTAL:" << sale.netTotal() << " PKR\n"
        << "===========================================\n";
    return out;
}
