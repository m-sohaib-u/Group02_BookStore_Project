#include "FictionBook.h"
#include <sstream>
using namespace std;

FictionBook::FictionBook() : Book(), genre_("General") {}
FictionBook::FictionBook(int id, const string &title, const string &author, const string &detail,
                         double price, int stock, int supplierId)
    : Book(id, title, author, price, stock, supplierId), genre_(detail) {}
FictionBook::FictionBook(const FictionBook &other) : Book(other), genre_(other.genre_) {}
FictionBook::~FictionBook() = default;
string FictionBook::category() const { return "Fiction"; }
string FictionBook::extraDetail() const { return genre_; }
string FictionBook::typeCode() const { return "F"; }
unique_ptr<Product> FictionBook::clone() const { return make_unique<FictionBook>(*this); }
string FictionBook::toRecord() const
{
    ostringstream out;
    out << typeCode() << '|' << getId() << '|' << getTitle() << '|' << getAuthor() << '|'
        << genre_ << '|' << getPrice() << '|' << getStock() << '|' << getSupplierId();
    return out.str();
}
