# Food Management System

A C++ command-line app for tracking inventory and billing customers. A sale updates the same stock record that the low-stock check reads.

[Read the implementation](./food.cpp) · [Try a sample sale](#try-a-sample-sale)

![Sample terminal sale. Five wraps at Rs. 80 each cost Rs. 360 after a 10% discount. Three of eight remain, triggering a low-stock alert.](./docs/sale.svg)

## Build and run

Use a C++11 compiler such as GCC or Clang. The program uses only the standard library.

```sh
git clone https://github.com/sargunpreeet/Food-Management-System.git
cd Food-Management-System
g++ -std=c++11 -Wall -Wextra -pedantic food.cpp -o food
./food
```

On Windows with MinGW, run `.\food.exe` in PowerShell after compiling.

## Try a sample sale

| Menu choice | What to enter | What to check |
| --- | --- | --- |
| **1** · Add food item | `Veg Wrap`, `80`, `veg`, `8` on separate lines | Eight wraps at Rs. 80 each |
| **6** · Generate bill | `Veg Wrap`, `5`, then `n` | A 10% discount brings the bill from Rs. 400 to Rs. 360 |
| **5** · Check low stock | No extra input | Three wraps remain, below the threshold of five |
| **7** · Exit | No extra input | The session ends |

The program prints these lines during the sale and stock check.

```text
Added to bill with Rs.40 discount.
Total Bill: Rs.360

Items with low stock (less than 5):
Name: Veg Wrap
Price: Rs.80
Category: veg
Quantity: 3
```

## How the inventory works

- `FoodItem` holds the name, price, category and quantity. `Inventory` stores up to 100 items in memory. Closing the program clears them.
- Menu options **2**, **3** and **4** list, delete and update items. Name lookups use an exact, case-sensitive match.
- `generateBill()` applies the discount separately to each line of five or more units. It skips lines with an unknown name or insufficient stock.

Use positive quantities and valid numbers. This example assumes well-formed input and uses floating-point prices.
