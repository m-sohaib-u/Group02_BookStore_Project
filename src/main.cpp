#include "AcademicBook.h"
#include "ChildrenBook.h"
#include "FictionBook.h"
#include "MembershipCard.h"
#include "SaleItem.h"
#include "StationeryItem.h"
#include "StoreException.h"
#include "StoreSystem.h"
#include "Utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

using namespace std;

namespace
{
    void showProducts(const StoreSystem &store)
    {
        vector<const Product *> sorted;
        for (const auto &product : store.getProducts())
            sorted.push_back(product.get());
        sort(sorted.begin(), sorted.end(), [](const Product *a, const Product *b)
             { return *a < *b; });
        cout << "\nID    " << left << setw(31) << "TITLE" << setw(13) << "CATEGORY"
             << right << setw(9) << "PRICE" << setw(7) << "STOCK" << '\n';
        cout << string(66, '-') << '\n';
        for (const Product *product : sorted)
            cout << *product << '\n';
    }

    void addProduct(StoreSystem &store)
    {
        cout << "Category: 1 Fiction, 2 Academic, 3 Children, 4 Stationery\n";
        const int category = readNumber<int>("Choose category: ", 1, 4);
        const int id = readNumber<int>("Product ID: ", 1, 999999);
        const string title = readLine("Title / item name: ");
        const string detail1 = readLine(category == 4 ? "Brand: " : "Author: ");
        string detail2;
        if (category != 4)
            detail2 = readLine(category == 1 ? "Genre: " : (category == 2 ? "Subject: " : "Age group: "));
        const double price = readNumber<double>("Selling price (PKR): ", 0.0, 10000000.0);
        const int stock = readNumber<int>("Opening stock: ", 0, 1000000);
        const int supplier = readNumber<int>("Supplier ID: ", 1, 999999);
        unique_ptr<Product> product;
        if (category == 1)
            product = make_unique<FictionBook>(id, title, detail1, detail2, price, stock, supplier);
        else if (category == 2)
            product = make_unique<AcademicBook>(id, title, detail1, detail2, price, stock, supplier);
        else if (category == 3)
            product = make_unique<ChildrenBook>(id, title, detail1, detail2, price, stock, supplier);
        else
            product = make_unique<StationeryItem>(id, title, detail1, price, stock, supplier);
        store.addProduct(move(product));
        cout << "Product added.\n";
    }

    void addSupplier(StoreSystem &store)
    {
        const int id = readNumber<int>("Supplier ID: ", 1, 999999);
        const string name = readLine("Supplier name: ");
        const string phone = readLine("Phone / email: ");
        store.addSupplier(Supplier(id, name, phone));
        cout << "Supplier added.\n";
    }

    void createPurchaseOrder(StoreSystem &store)
    {
        const int supplierId = readNumber<int>("Supplier ID: ", 1, 999999);
        const int productId = readNumber<int>("Product ID: ", 1, 999999);
        const int quantity = readNumber<int>("Quantity to order: ", 1, 100000);
        const double cost = readNumber<double>("Unit purchase cost (PKR): ", 0.0, 10000000.0);
        const int id = store.createPurchaseOrder(supplierId, PurchaseOrderLine(productId, quantity, cost), todayISO());
        cout << "Purchase order #" << id << " created (pending goods receipt).\n";
    }

    void receivePurchaseOrder(StoreSystem &store)
    {
        const int id = readNumber<int>("Purchase order ID to receive: ", 1, 999999);
        store.receivePurchaseOrder(id);
        cout << "Goods received; inventory and supplier payable updated.\n";
    }

    void checkout(StoreSystem &store)
    {
        vector<SaleItem> items;
        while (true)
        {
            const int id = readNumber<int>("Product ID (0 to finish): ", 0, 999999);
            if (id == 0)
                break;
            const Product *product = store.findProduct(id);
            if (!product)
            {
                cout << "Product not found.\n";
                continue;
            }
            const int quantity = readNumber<int>("Quantity: ", 1, 100000);
            items.emplace_back(product->getId(), product->getTitle(), product->getPrice(), quantity);
            if (readNumber<int>("Add another item? (1 yes / 0 no): ", 0, 1) == 0)
                break;
        }
        const int memberId = readNumber<int>("Membership ID (0 for no membership): ", 0, 999999);
        Sale sale = store.checkout(items, memberId, todayISO());
        cout << sale;
    }

    void processReturn(StoreSystem &store)
    {
        const int saleId = readNumber<int>("Sale ID for full return: ", 1, 999999);
        store.processFullReturn(saleId, todayISO());
        cout << "Full sale returned. Stock restored and refund recorded.\n";
    }

    void showDailySummary(const StoreSystem &store)
    {
        const string date = readLine("Date (YYYY-MM-DD; blank for today): ");
        const string target = date.empty() ? todayISO() : date;
        cout << "Net cash sales for " << target << ": PKR " << fixed << setprecision(2)
             << store.dailyCashSummary(target) << '\n';
    }

    void paySupplier(StoreSystem &store)
    {
        const int id = readNumber<int>("Supplier ID: ", 1, 999999);
        const double amount = readNumber<double>("Payment amount (PKR): ", 0.01, 100000000.0);
        const string note = readLine("Payment reference / note: ");
        store.recordSupplierPayment(id, amount, todayISO(), note);
        cout << "Supplier payment saved.\n";
    }

    void smartReorder(StoreSystem &store)
    {
        const auto suggestions = store.runSmartReorder(todayISO());
        cout << "\nSMART STOCK ANALYSIS (last 30 days)\n";
        cout << left << setw(7) << "ID" << setw(28) << "TITLE" << setw(12) << "UNITS/DAY"
             << setw(13) << "DAYS LEFT" << setw(13) << "STATUS" << "ORDER QTY\n";
        for (const auto &item : suggestions)
        {
            cout << left << setw(7) << item.productId << setw(28) << item.title.substr(0, 26)
                 << setw(12) << fixed << setprecision(2) << item.unitsPerDay
                 << setw(13) << (item.daysRemaining < 0 ? string("N/A") : to_string(item.daysRemaining))
                 << setw(13) << (item.slowMover ? "SLOW MOVER" : "WATCH") << item.suggestedQuantity << '\n';
        }
        cout << "Automatic draft purchase orders created for qualifying low-stock titles.\n";
    }

    void showSuppliers(const StoreSystem &store)
    {
        cout << "\nSUPPLIERS\n";
        for (const auto &supplier : store.getSuppliers())
            cout << supplier.getId() << " | " << supplier.getName() << " | " << supplier.getPhone()
                 << " | Payable: PKR " << fixed << setprecision(2) << supplier.getPayableBalance() << '\n';
    }

    void showSales(const StoreSystem &store)
    {
        cout << "\nRECENT / SAVED SALES\n";
        for (const auto &sale : store.getSales())
            cout << "Sale #" << sale.getId() << " | " << sale.getDate() << " | PKR "
                 << fixed << setprecision(2) << sale.netTotal() << '\n';
    }

    void printMenu()
    {
        cout << "\n========== BOOK STORE INVENTORY & SALES =========="
             << "\n1. View inventory"
             << "\n2. Add product"
             << "\n3. Add supplier"
             << "\n4. Create purchase order"
             << "\n5. Receive goods against purchase order"
             << "\n6. Point-of-sale checkout / receipt"
             << "\n7. Sales return (full sale)"
             << "\n8. Daily cash summary"
             << "\n9. Record supplier payment"
             << "\n10. Smart re-ordering analysis"
             << "\n11. View suppliers / payables"
             << "\n12. View sales history"
             << "\n0. Save and exit\n";
    }
}

int main()
{
    try
    {
        StoreSystem store("data");
        cout << "Book Store Inventory & Sales Management System\n";
        bool running = true;
        while (running)
        {
            printMenu();
            const int choice = readNumber<int>("Select option: ", 0, 12);
            try
            {
                switch (choice)
                {
                case 1:
                    showProducts(store);
                    break;
                case 2:
                    addProduct(store);
                    break;
                case 3:
                    addSupplier(store);
                    break;
                case 4:
                    createPurchaseOrder(store);
                    break;
                case 5:
                    receivePurchaseOrder(store);
                    break;
                case 6:
                    checkout(store);
                    break;
                case 7:
                    processReturn(store);
                    break;
                case 8:
                    showDailySummary(store);
                    break;
                case 9:
                    paySupplier(store);
                    break;
                case 10:
                    smartReorder(store);
                    break;
                case 11:
                    showSuppliers(store);
                    break;
                case 12:
                    showSales(store);
                    break;
                case 0:
                    store.save();
                    cout << "Data saved. Goodbye.\n";
                    running = false;
                    break;
                default:
                    break;
                }
                if (running && choice != 0)
                    store.save();
            }
            catch (const StoreException &ex)
            {
                cout << "Operation could not be completed: " << ex.what() << '\n';
            }
            catch (const exception &ex)
            {
                cout << "Unexpected error: " << ex.what() << '\n';
            }
        }
    }
    catch (const StoreException &ex)
    {
        cerr << "Application could not start: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
