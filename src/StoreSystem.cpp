#include "StoreSystem.h"
#include "AcademicBook.h"
#include "ChildrenBook.h"
#include "FictionBook.h"
#include "StationeryItem.h"
#include "StoreException.h"
#include "Utils.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

using namespace std;

namespace
{
    vector<string> readLines(const string &path)
    {
        ifstream file(path);
        vector<string> lines;
        if (!file)
            return lines; // New/empty data directory is permitted.
        string line;
        while (getline(file, line))
            if (!line.empty())
                lines.push_back(line);
        if (file.bad())
            throw StoreException("Could not read file: " + path);
        return lines;
    }
    template <typename Range, typename Writer>
    void writeRecords(const string &path, const Range &records, Writer writer)
    {
        ofstream file(path, ios::trunc);
        if (!file)
            throw StoreException("Could not open file for writing: " + path);
        for (const auto &record : records)
            file << writer(record) << '\n';
        if (!file)
            throw StoreException("Failed while writing file: " + path);
    }
}

StoreSystem::StoreSystem(const string &dataDirectory) : dataDirectory_(dataDirectory) { load(); }
void StoreSystem::load()
{
    try
    {
        filesystem::create_directories(dataDirectory_);
        products_.clear();
        suppliers_.clear();
        purchaseOrders_.clear();
        memberships_.clear();
        sales_.clear();
        returns_.clear();
        payments_.clear();
        loadProducts();
        loadSuppliers();
        loadPurchaseOrders();
        loadMemberships();
        loadSales();
        loadReturns();
        loadPayments();
        for (const auto &sale : sales_)
        {
            for (const auto &item : sale.getItems())
            {
                if (Product *product = findProduct(item.getProductId()))
                    product->recordSale(item.getQuantity());
            }
        }
    }
    catch (const StoreException &)
    {
        throw;
    }
    catch (const exception &ex)
    {
        throw StoreException(string("Data loading failed: ") + ex.what());
    }
}
unique_ptr<Product> StoreSystem::productFromRecord(const string &record) const
{
    const auto f = split(record, '|');
    if (f.size() != 8)
        throw StoreException("Malformed product record: " + record);
    const int id = stoi(f[1]);
    const double price = stod(f[5]);
    const int stock = stoi(f[6]);
    const int supplier = stoi(f[7]);
    if (f[0] == "F")
        return make_unique<FictionBook>(id, f[2], f[3], f[4], price, stock, supplier);
    if (f[0] == "A")
        return make_unique<AcademicBook>(id, f[2], f[3], f[4], price, stock, supplier);
    if (f[0] == "C")
        return make_unique<ChildrenBook>(id, f[2], f[3], f[4], price, stock, supplier);
    if (f[0] == "S")
        return make_unique<StationeryItem>(id, f[2], f[3], price, stock, supplier);
    throw StoreException("Unknown product category code: " + f[0]);
}
void StoreSystem::loadProducts()
{
    for (const auto &line : readLines(dataDirectory_ + "/products.txt"))
        products_.push_back(productFromRecord(line));
}
void StoreSystem::loadSuppliers()
{
    for (const auto &line : readLines(dataDirectory_ + "/suppliers.txt"))
    {
        auto f = split(line, '|');
        if (f.size() != 4)
            throw StoreException("Malformed supplier record.");
        suppliers_.emplace_back(stoi(f[0]), f[1], f[2], stod(f[3]));
    }
}
void StoreSystem::loadPurchaseOrders()
{
    for (const auto &line : readLines(dataDirectory_ + "/purchase_orders.txt"))
    {
        auto f = split(line, '|');
        if (f.size() != 5)
            throw StoreException("Malformed purchase order record.");
        vector<PurchaseOrderLine> lines;
        if (!f[4].empty())
            for (const auto &part : split(f[4], ';'))
            {
                auto x = split(part, ',');
                if (x.size() != 3)
                    throw StoreException("Malformed purchase order line.");
                lines.emplace_back(stoi(x[0]), stoi(x[1]), stod(x[2]));
            }
        purchaseOrders_.emplace_back(stoi(f[0]), stoi(f[1]), f[2], f[3] == "1", lines);
    }
}
void StoreSystem::loadMemberships()
{
    for (const auto &line : readLines(dataDirectory_ + "/memberships.txt"))
    {
        auto f = split(line, '|');
        if (f.size() != 4)
            throw StoreException("Malformed membership record.");
        memberships_.emplace_back(stoi(f[0]), f[1], stod(f[2]), f[3] == "1");
    }
}
void StoreSystem::loadSales()
{
    for (const auto &line : readLines(dataDirectory_ + "/sales.txt"))
        sales_.push_back(Sale::fromRecord(line));
}
void StoreSystem::loadReturns()
{
    for (const auto &line : readLines(dataDirectory_ + "/returns.txt"))
    {
        auto f = split(line, '|');
        if (f.size() != 4)
            throw StoreException("Malformed return record.");
        returns_.emplace_back(stoi(f[0]), stoi(f[1]), f[2], stod(f[3]));
    }
}
void StoreSystem::loadPayments()
{
    for (const auto &line : readLines(dataDirectory_ + "/supplier_payments.txt"))
    {
        auto f = split(line, '|');
        if (f.size() != 5)
            throw StoreException("Malformed supplier payment record.");
        payments_.emplace_back(stoi(f[0]), stoi(f[1]), f[2], stod(f[3]), f[4]);
    }
}
void StoreSystem::save() const
{
    try
    {
        filesystem::create_directories(dataDirectory_);
        writeRecords(dataDirectory_ + "/products.txt", products_, [](const auto &p)
                     { return p->toRecord(); });
        writeRecords(dataDirectory_ + "/suppliers.txt", suppliers_, [](const auto &s)
                     { return s.toRecord(); });
        writeRecords(dataDirectory_ + "/purchase_orders.txt", purchaseOrders_, [](const auto &p)
                     { return p.toRecord(); });
        writeRecords(dataDirectory_ + "/memberships.txt", memberships_, [](const auto &m)
                     { return m.toRecord(); });
        writeRecords(dataDirectory_ + "/sales.txt", sales_, [](const auto &s)
                     { return s.toRecord(); });
        writeRecords(dataDirectory_ + "/returns.txt", returns_, [](const auto &r)
                     { return r.toRecord(); });
        writeRecords(dataDirectory_ + "/supplier_payments.txt", payments_, [](const auto &p)
                     { return p.toRecord(); });
    }
    catch (const StoreException &)
    {
        throw;
    }
    catch (const exception &ex)
    {
        throw StoreException(string("Data saving failed: ") + ex.what());
    }
}
const vector<unique_ptr<Product>> &StoreSystem::getProducts() const { return products_; }
const vector<Supplier> &StoreSystem::getSuppliers() const { return suppliers_; }
const vector<PurchaseOrder> &StoreSystem::getPurchaseOrders() const { return purchaseOrders_; }
const vector<Sale> &StoreSystem::getSales() const { return sales_; }
Product *StoreSystem::findProduct(int id)
{
    auto it = findMatching(products_, [id](const auto &p)
                           { return p->getId() == id; });
    return it == products_.end() ? nullptr : it->get();
}
const Product *StoreSystem::findProduct(int id) const
{
    auto it = find_if(products_.begin(), products_.end(), [id](const auto &p)
                      { return p->getId() == id; });
    return it == products_.end() ? nullptr : it->get();
}
Supplier *StoreSystem::findSupplier(int id)
{
    auto it = findMatching(suppliers_, [id](const Supplier &s)
                           { return s.getId() == id; });
    return it == suppliers_.end() ? nullptr : &(*it);
}
const MembershipCard *StoreSystem::findMembership(int memberId) const
{
    auto it = find_if(memberships_.begin(), memberships_.end(), [memberId](const MembershipCard &m)
                      { return m.getMemberId() == memberId && m.isActive(); });
    return it == memberships_.end() ? nullptr : &(*it);
}
void StoreSystem::addProduct(unique_ptr<Product> product)
{
    if (!product)
        throw StoreException("Cannot add an empty product pointer.");
    if (findProduct(product->getId()))
        throw StoreException("A product with this ID already exists.");
    if (!findSupplier(product->getSupplierId()))
        throw StoreException("Supplier ID does not exist.");
    products_.push_back(move(product));
}
void StoreSystem::addSupplier(const Supplier &supplier)
{
    if (findSupplier(supplier.getId()))
        throw StoreException("A supplier with this ID already exists.");
    suppliers_.push_back(supplier);
}
int StoreSystem::createPurchaseOrder(int supplierId, const PurchaseOrderLine &line, const string &date)
{
    if (!findSupplier(supplierId))
        throw StoreException("Supplier was not found.");
    if (!findProduct(line.getProductId()))
        throw StoreException("Product was not found.");
    PurchaseOrder order(supplierId, date);
    order.addLine(line);
    const int id = order.getId();
    purchaseOrders_.push_back(order);
    return id;
}
void StoreSystem::receivePurchaseOrder(int purchaseOrderId)
{
    auto it = findMatching(purchaseOrders_, [purchaseOrderId](const PurchaseOrder &p)
                           { return p.getId() == purchaseOrderId; });
    if (it == purchaseOrders_.end())
        throw StoreException("Purchase order was not found.");
    if (it->isReceived())
        throw StoreException("Purchase order is already marked received.");
    Supplier *supplier = findSupplier(it->getSupplierId());
    if (!supplier)
        throw StoreException("Purchase order supplier does not exist.");
    for (const auto &line : it->getLines())
    {
        Product *product = findProduct(line.getProductId());
        if (!product)
            throw StoreException("A product in this order no longer exists.");
        product->addStock(line.getQuantity());
    }
    supplier->addPayable(it->total());
    it->markReceived();
}
Sale StoreSystem::checkout(const vector<SaleItem> &items, int memberId, const string &date)
{
    if (items.empty())
        throw StoreException("A sale must contain at least one item.");
    map<int, int> quantities;
    for (const auto &item : items)
        quantities[item.getProductId()] += item.getQuantity();
    for (const auto &entry : quantities)
    {
        const Product *product = findProduct(entry.first);
        if (!product)
            throw StoreException("Product ID " + to_string(entry.first) + " was not found.");
        if (entry.second > product->getStock())
            throw StoreException("Not enough stock for " + product->getTitle() + ".");
    }
    double discount = 0.0;
    if (memberId != 0)
    {
        const MembershipCard *membership = findMembership(memberId);
        if (!membership)
            throw StoreException("Active membership card was not found.");
        discount = membership->getDiscountRate();
    }
    Sale sale(date, memberId, discount);
    for (const auto &item : items)
        sale += item;
    for (const auto &entry : quantities)
    {
        Product *product = findProduct(entry.first);
        product->removeStock(entry.second);
        product->recordSale(entry.second);
    }
    sales_.push_back(sale);
    return sale;
}
void StoreSystem::processFullReturn(int saleId, const string &date)
{
    auto saleIt = findMatching(sales_, [saleId](const Sale &s)
                               { return s.getId() == saleId; });
    if (saleIt == sales_.end())
        throw StoreException("Sale was not found.");
    const auto prior = find_if(returns_.begin(), returns_.end(), [saleId](const SalesReturn &r)
                               { return r.getSaleId() == saleId; });
    if (prior != returns_.end())
        throw StoreException("This sale has already been returned.");
    for (const auto &item : saleIt->getItems())
    {
        Product *product = findProduct(item.getProductId());
        if (!product)
            throw StoreException("Returned product was not found.");
        product->addStock(item.getQuantity());
    }
    returns_.emplace_back(saleId, date, saleIt->netTotal());
}
void StoreSystem::recordSupplierPayment(int supplierId, double amount, const string &date, const string &note)
{
    Supplier *supplier = findSupplier(supplierId);
    if (!supplier)
        throw StoreException("Supplier was not found.");
    supplier->makePayment(amount);
    payments_.emplace_back(supplierId, date, amount, note);
}
double StoreSystem::dailyCashSummary(const string &date) const
{
    double salesTotal = 0.0, returnsTotal = 0.0;
    for (const auto &sale : sales_)
        if (sale.getDate() == date)
            salesTotal += sale.netTotal();
    for (const auto &saleReturn : returns_)
    {
        if (saleReturn.getDate() == date)
            returnsTotal += saleReturn.getAmount();
    }
    return salesTotal - returnsTotal;
}
vector<ReorderSuggestion> StoreSystem::runSmartReorder(const string &date)
{
    (void)date;
    map<int, int> soldLast30;
    for (const auto &sale : sales_)
    {
        if (isWithinLastDays(sale.getDate(), 30))
            for (const auto &item : sale.getItems())
                soldLast30[item.getProductId()] += item.getQuantity();
    }
    set<int> hasOpenOrder;
    for (const auto &order : purchaseOrders_)
    {
        if (!order.isReceived())
            for (const auto &line : order.getLines())
                hasOpenOrder.insert(line.getProductId());
    }
    vector<ReorderSuggestion> suggestions;
    map<int, PurchaseOrder> newOrders;
    for (const auto &productPtr : products_)
    {
        const Product &product = *productPtr;
        const int units = soldLast30[product.getId()];
        const double daily = static_cast<double>(units) / 30.0;
        const double daysLeft = daily > 0.0 ? static_cast<double>(product.getStock()) / daily : -1.0;
        const bool slow = units <= 1;
        const int reorderLevel = max(3, static_cast<int>(ceil(daily * 7.0)));
        int suggested = 0;
        if (units > 0 && product.getStock() <= reorderLevel && hasOpenOrder.count(product.getId()) == 0)
        {
            suggested = max(10, static_cast<int>(ceil(daily * 30.0)) - product.getStock());
            suggestions.push_back({product.getId(), product.getTitle(), daily, daysLeft, slow, suggested, product.getSupplierId()});
            auto orderIt = newOrders.find(product.getSupplierId());
            if (orderIt == newOrders.end())
                orderIt = newOrders.emplace(product.getSupplierId(), PurchaseOrder(product.getSupplierId(), todayISO())).first;
            orderIt->second.addLine(PurchaseOrderLine(product.getId(), suggested, product.getPrice() * 0.70));
        }
        else if (slow || (daily > 0.0 && daysLeft <= 14.0))
        {
            suggestions.push_back({product.getId(), product.getTitle(), daily, daysLeft, slow, 0, product.getSupplierId()});
        }
    }
    for (auto &entry : newOrders)
        purchaseOrders_.push_back(entry.second);
    return suggestions;
}
