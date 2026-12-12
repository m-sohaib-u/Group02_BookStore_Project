# Group 02 - Book Store Inventory & Sales Management System

**Course:** Object Oriented Programming Lab (C++)  
**Section:** B  
**Instructor:** Salman Ghafoor  
**Group:** 2  
**Project:** Book Store Inventory & Sales Management System

## Group members (as allocated in the supplied project brief)

| Member | Registration |
|---|---|
| Minahil Masood | 2026(S)-AI-69 |
| Huda Saifullah | 2026(S)-AI-78 |
| Muhammad Sohaib Ullah | 2026(S)-AI-93 |
| Rohail Ahmed | 2026(S)-AI-106 |

## Important academic-integrity note

The supplied project brief says AI tools may be used only for understanding concepts and debugging help. Treat this code as a **learning/reference scaffold**, not as a submission to copy unchanged. Every member must understand, test, adapt, and be able to explain the code. Add your group's actual changes and declare AI assistance in the report as required by the brief.

## Features implemented

- Inherited product catalogue: Fiction, Academic, Children, and Stationery.
- Supplier records, purchase orders, goods receipt, stock updates, and supplier payables.
- Menu-driven point-of-sale checkout with membership discounts and printed receipt.
- Full-sale returns, daily net cash summary, and supplier payment records.
- Smart re-order analysis using the previous 30 days of saved sales: average units/day, estimated days of stock, slow-mover flag, and automatic draft purchase orders for low-stock titles.
- Text-file persistence; data is loaded at start and saved after successful menu actions and on exit.
- Input range/type checks and custom exception handling.

## Folder structure

```text
Group02_BookStore_Project/
  src/           all class headers (.h), implementations (.cpp), and main.cpp
  data/          sample records and persistent text files
  docs/          proposal, UML, report, contribution sheet
  README.md
  Makefile
```

## Build requirements

- C++17 compiler (`g++` recommended)
- Standard C++ library only; no third-party dependency

### Linux / macOS / WSL

```bash
make
./bookstore
```

### Windows (MinGW-w64)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/*.cpp -o bookstore.exe
bookstore.exe
```

The application expects the working directory to be the project root so it can find the `data/` folder. Run it from the root directory.

## Menu guide

1. View inventory (alphabetical order).  
2. Add a product.  
3. Add a supplier.  
4. Create a purchase order.  
5. Receive goods against a purchase order. Receiving adds units to inventory and increases the supplier payable balance.  
6. Checkout: add product IDs and quantities, optionally apply an active membership card, then print a receipt.  
7. Return an entire sale by sale ID. Partial returns are not included in this learning version.  
8. Show net cash sales for a date (`YYYY-MM-DD`).  
9. Record a supplier payment (cannot exceed the payable balance).  
10. Run 30-day smart re-order analysis. Qualifying products create draft POs automatically.  
11. View suppliers and balances.  
12. View saved sales.  
0. Save and exit.

## Sample data

`data/` ships with 14 products, 10 suppliers, 10 membership cards, 10 sales, 10 historical purchase orders, and 10 supplier payment records. The files are plain text using `|` as the main field separator. Sale items and PO lines are separated by `;`.

## Important implementation notes

- Product records use a type code: `F` Fiction, `A` Academic, `C` Children, `S` Stationery.
- Existing sales are read as historical transactions. Current product stock is stored in `products.txt`; the app reconstructs 30-day sales velocity from `sales.txt` without decrementing stock again at load time.
- A purchase order in status `0` is pending; status `1` is received.
- The smart re-order rule uses a seven-day coverage threshold, marks a product a slow mover at one or fewer units sold in the previous 30 days, and suggests a 30-day supply (minimum 10 units) when it generates a PO. These are project policy assumptions and can be tuned by the group.
- The sample `sales.txt` contains records dated in November/December 2026. The 30-day analysis naturally changes as dates pass.

## Testing

See `docs/Project_Report.pdf` for the test plan and expected behaviour. Test invalid menu choices, invalid quantities, unknown IDs, over-selling, duplicate returns, duplicate product/supplier IDs, and invalid supplier payments before demonstration.

## Known limitations / future work

- Returns are full-sale only; partial item returns are a suitable extension.
- The console receipt is printed to the terminal; PDF receipt export and GUI are not included.
- Dates are stored as ISO text; this is a small lab project, not an audited accounting platform.
- Add user roles/login, tax rules, barcode search, and stronger transactional rollback as future enhancements.
