#ifndef PRODUCT_H
#define PRODUCT_H
#include <memory>
#include <ostream>
#include <string>

using namespace std;

// Abstract base class for every item held in store inventory.
class Product
{
private:
    int id_;
    string title_;
    double price_;
    int stock_;
    int supplierId_;
    int unitsSold_;
    static int nextId_;

public:
    Product();
    Product(int id, const string &title, double price, int stock, int supplierId);
    Product(const Product &other);
    virtual ~Product();
    Product &operator=(const Product &other) = default;

    int getId() const;
    const string &getTitle() const;
    double getPrice() const;
    int getStock() const;
    int getSupplierId() const;
    int getUnitsSold() const;
    void setPrice(double price);
    void setStock(int stock);
    void addStock(int quantity);
    void removeStock(int quantity);
    void recordSale(int quantity);

    virtual string category() const = 0;
    virtual string extraDetail() const = 0;
    virtual string typeCode() const = 0;
    virtual unique_ptr<Product> clone() const = 0;
    virtual string toRecord() const = 0;

    bool operator==(const Product &other) const;
    bool operator<(const Product &other) const;
    friend ostream &operator<<(ostream &out, const Product &product);
};
#endif
