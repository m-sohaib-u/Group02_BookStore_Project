#ifndef STORE_SYSTEM_H
#define STORE_SYSTEM_H
#include "MembershipCard.h"
#include "Product.h"
#include "PurchaseOrder.h"
#include "Sale.h"
#include "SalesReturn.h"
#include "Supplier.h"
#include "SupplierPayment.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

using namespace std;

struct ReorderSuggestion
{
    int productId;
    string title;
    double unitsPerDay;
    double daysRemaining;
    bool slowMover;
    int suggestedQuantity;
    int supplierId;
};

// Application/service layer: coordinates inventory, sales, suppliers, and persistence.
class StoreSystem
{
private:
    string dataDirectory_;
    vector<unique_ptr<Product>> products_;
    vector<Supplier> suppliers_;
    vector<PurchaseOrder> purchaseOrders_;
    vector<MembershipCard> memberships_;
    vector<Sale> sales_;
    vector<SalesReturn> returns_;
    vector<SupplierPayment> payments_;
    void loadProducts();
    void loadSuppliers();
    void loadPurchaseOrders();
    void loadMemberships();
    void loadSales();
    void loadReturns();
    void loadPayments();
    unique_ptr<Product> productFromRecord(const string &record) const;

public:
    explicit StoreSystem(const string &dataDirectory = "data");
    void load();
    void save() const;
    const vector<unique_ptr<Product>> &getProducts() const;
    const vector<Supplier> &getSuppliers() const;
    const vector<PurchaseOrder> &getPurchaseOrders() const;
    const vector<Sale> &getSales() const;
    Product *findProduct(int id);
    const Product *findProduct(int id) const;
    Supplier *findSupplier(int id);
    const MembershipCard *findMembership(int memberId) const;
    void addProduct(unique_ptr<Product> product);
    void addSupplier(const Supplier &supplier);
    int createPurchaseOrder(int supplierId, const PurchaseOrderLine &line, const string &date);
    void receivePurchaseOrder(int purchaseOrderId);
    Sale checkout(const vector<SaleItem> &items, int memberId, const string &date);
    void processFullReturn(int saleId, const string &date);
    void recordSupplierPayment(int supplierId, double amount, const string &date, const string &note);
    double dailyCashSummary(const string &date) const;
    vector<ReorderSuggestion> runSmartReorder(const string &date);
};
#endif
