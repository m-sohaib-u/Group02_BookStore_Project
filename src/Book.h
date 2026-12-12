#ifndef BOOK_H
#define BOOK_H
#include "Product.h"
#include <string>

using namespace std;

// Intermediate class: Book -> concrete book categories.
class Book : public Product
{
private:
    string author_;

public:
    Book();
    Book(int id, const string &title, const string &author, double price, int stock, int supplierId);
    Book(const Book &other);
    ~Book() override;
    const string &getAuthor() const;
};
#endif
