#include "AdminMenu.h"
#include "AdminManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>


AdminMenu::AdminMenu(AdminManager& adminManager) : adminManager(adminManager) {}

void AdminMenu::showMenu() const {
    std::cout << "\n===== REAL MADRID ADMIN =====\n";
    std::cout << "1. Add Category\n";
    std::cout << "2. Add Product\n";
    std::cout << "3. Change Product Price\n";
    std::cout << "4. Add Stock\n";
    std::cout << "5. Back\n";
    std::cout << "Choose option: ";

}


void AdminMenu::run() {

    int choice = 0;

    while (choice != 5) {

        showMenu();

        std::cin >> choice;

        switch (choice) {

            case 1:

                addCategory();
                break;

            case 2:

                addProduct();
                break;

            case 3:

                changePrice();
                break;

            case 4:

                addStock();
                break;

            case 5:

                break;

            default:

                std::cout << "Invalid option!\n";
        }
    }
}


void AdminMenu::addCategory() {

    std::string id;
    std::string name;

    std::cout << "Enter category ID: ";
    std::cin >> id;

    std::cout << "Enter category name: ";
    std::getline(std::cin >> std::ws, name);

    adminManager.addCategory(id, name);
    std::cout << "Category added successfully" << std::endl;

}


void AdminMenu::addProduct()  {

    std::string id;
    std::string name;
    std::string categoryId;
    long long priceCents;
    int stockQuantity;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    std::cout << "Enter product name: ";
    std::getline(std::cin >> std::ws, name);

    std::cout << "Enter category ID: ";
    std::cin >> categoryId;

    std::cout << "Enter price (cents): ";
    std::cin >> priceCents;

    std::cout << "Enter stock quantity: ";
    std::cin >> stockQuantity;

    adminManager.addProduct(id, name, categoryId, priceCents, stockQuantity);

    std::cout << "Product added successfully!\n";

}


void AdminMenu::changePrice()   {

    std::string id;
    long long newPrice;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    std::cout << "Enter new price (cents): ";
    std::cin >> newPrice;

    adminManager.changePrice(id, newPrice);

    std::cout << "Price updated successfully!\n";

}


void AdminMenu::addStock() {

    std::string id;
    int quantity;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    std::cout << "Enter quantity to add: ";
    std::cin >> quantity;

    adminManager.addStock(id, quantity);

    std::cout << "Stock updated successfully!\n";

}
