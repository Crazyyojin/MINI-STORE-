# MINI STORE

A console-based **Store Inventory and Sales System** written in C. It helps a small store manage products, process sales and keep records.

## Features

- View products, with `LOW` and `OUT` stock notes
- Search products by name (not case-sensitive)
- Sort by name, price, stock or best seller
- Restock items and add new products
- Cart-based sales with stock checking
- Payment by Cash, GCash or PayMaya
- Receipts, sales report and receipt history
- Inventory saved to a file

> **Note:** GCash and PayMaya payments are simulated for school purposes only. No real money is processed.

## How to Run

You need a C compiler such as GCC. Save the source code as `store.c`, then run:

```bash
gcc store.c -o store
./store
```

On Windows, run `store.exe` after compiling.

## Menu

| No. | Option |
|-----|--------|
| 1 | View Products |
| 2 | New Sale |
| 3 | Search Product |
| 4 | Sort Products |
| 5 | Restock Product |
| 6 | Add New Products |
| 7 | Sales Report |
| 8 | Receipt History |
| 9 | Save & Exit |

## Files

| File | Purpose |
|------|---------|
| `store.c` | Source code |
| `Inventory.txt` | Saved products (created by the program) |
| `Receipt.txt` | Saved receipts (created by the program) |

If `Inventory.txt` does not exist, the program loads 57 default products.

## C Concepts Used

Structures, enums, arrays, pointers, function pointers, file handling and dynamic memory (`malloc`, `calloc`, `realloc`, `free`).

## Author

**Eugene P. Clarito**, BSIT-1A
