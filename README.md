# Real Madrid Fan Shop

A C++17 console application for browsing Real Madrid merchandise and managing a shop catalog. The main menu separates customer shopping from password-protected inventory management.

**Build status — source snapshot.** The uploaded source does not currently compile with GCC in C++17 mode. The known issues below describe what needs attention before the program can run.

## Client and Admin menus

| Role | Available actions |
| --- | --- |
| Client | Browse products by category, add products to a basket, review the basket and check out. |
| Admin | Create categories, add products, change prices in cents and replenish stock. |

The admin login includes a one-minute lockout after repeated failed attempts. The hardcoded password in `RealStore.cpp` is a public demonstration credential. Use it only for local practice.

## Object-oriented design

- **Application and menus.** `main.cpp` starts the `StoreApp` declared in `RealStore.h`. Its main loop routes input to `ClientMenu` or `AdminMenu`. The menus delegate shop operations to `ClientManager` and `AdminManager`.
- **Catalog and storage.** `Category` and `Product` represent catalog entries. `CategoryRepository` and `ProductRepository` handle local storage in `categories.dat` and `products.dat`. Git ignores these files so each working directory can keep its own data.
- **Checkout.** `Basket` groups selected items. `OrderProcessor` coordinates checkout and uses a polymorphic `DiscountPolicy`. The implementations support no discount, a fixed reduction or a percentage reduction.

## Building and diagnosing the snapshot

Use a C++17 compiler and standard library. To reproduce the build check with GCC from the repository root, run the following command in a POSIX shell.

```sh
g++ -std=c++17 *.cpp -o fan-shop
```

Known blockers include the following.

- Several files include `Category.h`, which is absent. A `Category` declaration appears in `Product.h`.
- The archive names the menu header `CLientMenu.h`, while the includes request `ClientMenu.h`. These differ on case-sensitive filesystems.
- The loop in `Basket.cpp` at line 20 omits the index name in its initializer.
- The declaration and definition of `OrderProcessor::checkout` take different arguments.
- `ProductFileHelper.cpp` lacks required declarations and has an unmatched closing brace.
- `RealStore.h` and `StoreApp.h` declare different versions of `StoreApp`. The entry point uses the former.

After resolving the build errors, launch the executable with `./fan-shop` from a writable directory.
