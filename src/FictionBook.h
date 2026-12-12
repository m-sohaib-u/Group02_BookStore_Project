#ifndef FICTIONBOOK_H
#define FICTIONBOOK_H
#include "Book.h"
#include <memory>
#include <string>

using namespace std;

class FictionBook : public Book
{
private:
    string genre_;

public:
    FictionBook();
    FictionBook(int id, const string &title, const string &author, const string &detail,
                double price, int stock, int supplierId);
    FictionBook(const FictionBook &other);
    ~FictionBook() override;
    string category() const override;
    string extraDetail() const override;
    string typeCode() const override;
    unique_ptr<Product> clone() const override;
    string toRecord() const override;
};
#endif
