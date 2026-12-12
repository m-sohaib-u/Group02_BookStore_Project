#include "Book.h"
using namespace std;

Book::Book() : Product(), author_("Unknown") {}
Book::Book(int id, const string &title, const string &author, double price, int stock, int supplierId)
    : Product(id, title, price, stock, supplierId), author_(author) {}
Book::Book(const Book &other) : Product(other), author_(other.author_) {}
Book::~Book() = default;
const string &Book::getAuthor() const { return author_; }
