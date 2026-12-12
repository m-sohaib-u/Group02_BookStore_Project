#include "Product.h"
#include "StoreException.h"
#include <iomanip>
using namespace std;

int Product::nextId_ = 1000;
Product::Product() : id_(nextId_++), title_("Untitled"), price_(0.0), stock_(0), supplierId_(0), unitsSold_(0) {}
Product::Product(int id, const string &title, double price, int stock, int supplierId)
    : id_(id), title_(title), price_(price), stock_(stock), supplierId_(supplierId), unitsSold_(0)
{
    if (id <= 0 || title.empty() || price < 0.0 || stock < 0 || supplierId < 0)
        throw StoreException("Invalid product information.");
}
Product::Product(const Product &other)
    : id_(other.id_), title_(other.title_), price_(other.price_), stock_(other.stock_),
      supplierId_(other.supplierId_), unitsSold_(other.unitsSold_) {}
Product::~Product() = default;
int Product::getId() const { return id_; }
const string &Product::getTitle() const { return title_; }
double Product::getPrice() const { return price_; }
int Product::getStock() const { return stock_; }
int Product::getSupplierId() const { return supplierId_; }
int Product::getUnitsSold() const { return unitsSold_; }
void Product::setPrice(double price)
{
    if (price < 0.0)
        throw StoreException("Price cannot be negative.");
    price_ = price;
}
void Product::setStock(int stock)
{
    if (stock < 0)
        throw StoreException("Stock cannot be negative.");
    stock_ = stock;
}
void Product::addStock(int quantity)
{
    if (quantity <= 0)
        throw StoreException("Quantity must be positive.");
    stock_ += quantity;
}
void Product::removeStock(int quantity)
{
    if (quantity <= 0 || quantity > stock_)
        throw StoreException("Insufficient stock or invalid quantity.");
    stock_ -= quantity;
}
void Product::recordSale(int quantity)
{
    if (quantity <= 0)
        throw StoreException("Sale quantity must be positive.");
    unitsSold_ += quantity;
}
bool Product::operator==(const Product &other) const { return id_ == other.id_; }
bool Product::operator<(const Product &other) const { return title_ < other.title_; }
ostream &operator<<(ostream &out, const Product &product)
{
    out << left << setw(6) << product.id_ << setw(31) << product.title_.substr(0, 29)
        << setw(13) << product.category() << right << setw(9) << fixed
        << setprecision(2) << product.price_ << setw(7) << product.stock_;
    return out;
}
