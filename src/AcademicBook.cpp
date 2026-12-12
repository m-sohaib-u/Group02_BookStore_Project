#include "AcademicBook.h"
#include <sstream>
using namespace std;

AcademicBook::AcademicBook() : Book(), subject_("General") {}
AcademicBook::AcademicBook(int id, const string &title, const string &author, const string &detail,
                           double price, int stock, int supplierId)
    : Book(id, title, author, price, stock, supplierId), subject_(detail) {}
AcademicBook::AcademicBook(const AcademicBook &other) : Book(other), subject_(other.subject_) {}
AcademicBook::~AcademicBook() = default;
string AcademicBook::category() const { return "Academic"; }
string AcademicBook::extraDetail() const { return subject_; }
string AcademicBook::typeCode() const { return "A"; }
unique_ptr<Product> AcademicBook::clone() const { return make_unique<AcademicBook>(*this); }
string AcademicBook::toRecord() const
{
    ostringstream out;
    out << typeCode() << '|' << getId() << '|' << getTitle() << '|' << getAuthor() << '|'
        << subject_ << '|' << getPrice() << '|' << getStock() << '|' << getSupplierId();
    return out.str();
}
