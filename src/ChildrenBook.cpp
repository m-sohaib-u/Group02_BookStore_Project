#include "ChildrenBook.h"
#include <sstream>
using namespace std;

ChildrenBook::ChildrenBook() : Book(), ageGroup_("General") {}
ChildrenBook::ChildrenBook(int id, const string &title, const string &author, const string &detail,
                           double price, int stock, int supplierId)
    : Book(id, title, author, price, stock, supplierId), ageGroup_(detail) {}
ChildrenBook::ChildrenBook(const ChildrenBook &other) : Book(other), ageGroup_(other.ageGroup_) {}
ChildrenBook::~ChildrenBook() = default;
string ChildrenBook::category() const { return "Children"; }
string ChildrenBook::extraDetail() const { return ageGroup_; }
string ChildrenBook::typeCode() const { return "C"; }
unique_ptr<Product> ChildrenBook::clone() const { return make_unique<ChildrenBook>(*this); }
string ChildrenBook::toRecord() const
{
    ostringstream out;
    out << typeCode() << '|' << getId() << '|' << getTitle() << '|' << getAuthor() << '|'
        << ageGroup_ << '|' << getPrice() << '|' << getStock() << '|' << getSupplierId();
    return out.str();
}
