#ifndef CHILDRENBOOK_H
#define CHILDRENBOOK_H
#include "Book.h"
#include <memory>
#include <string>

using namespace std;

class ChildrenBook : public Book
{
private:
    string ageGroup_;

public:
    ChildrenBook();
    ChildrenBook(int id, const string &title, const string &author, const string &detail,
                 double price, int stock, int supplierId);
    ChildrenBook(const ChildrenBook &other);
    ~ChildrenBook() override;
    string category() const override;
    string extraDetail() const override;
    string typeCode() const override;
    unique_ptr<Product> clone() const override;
    string toRecord() const override;
};
#endif
