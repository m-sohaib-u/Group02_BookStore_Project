#ifndef ACADEMICBOOK_H
#define ACADEMICBOOK_H
#include "Book.h"
#include <memory>
#include <string>

using namespace std;

class AcademicBook : public Book
{
private:
    string subject_;

public:
    AcademicBook();
    AcademicBook(int id, const string &title, const string &author, const string &detail,
                 double price, int stock, int supplierId);
    AcademicBook(const AcademicBook &other);
    ~AcademicBook() override;
    string category() const override;
    string extraDetail() const override;
    string typeCode() const override;
    unique_ptr<Product> clone() const override;
    string toRecord() const override;
};
#endif
