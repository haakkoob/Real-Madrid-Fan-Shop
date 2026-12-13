#include "ClientMenu.h"
#include "ClientManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>


ClientMenu::ClientMenu(ClientManager& clientManager) : clientManager(clientManager) {}


void CLientMenu::showMenu() const {

    std::cout << "\n ===== REAL MADRID FAN SHOP =====\n";
    std::cout << "1. Products\n";
    std::cout << "2. View Basket\n";
    std::cout << "3. Checkout\n";
    std::cout << "4. Back\n";
    std::cout << "Choose option: ";

}


void ClientMenu::run() {

    int choice = 0;

    while (choice != 4) {

        showMenu();

        if (!(std::cin >> choice)) {
            return;
        }

        try {

            switch (choice) {

                case 1: showCategories(); break;
                case 2: showBasket(); break;
                case 3: checkout(); break;
                case 4: break;

                default:
                    std::cout << "Invalid option!\n";
            }

        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}




void ClientMenu::showCategories() {

    std::vector<Category> categories = clientManager.getCategories();

    int choice = -1;

    while (choice != 0) {

        std::cout << "\n===== CATEGORIES =====\n";

        for (size_t i = 0; i < categories.size(); ++i) {
            std::cout << i + 1 << ". " << categories[i].getName() << '\n';
        }

        std::cout << "0. Back\n";
        std::cout << "Choose category: ";

        if (!(std::cin >> choice)) {
            return;
        }

        if (choice >= 1 && choice <= static_cast<int>(categories.size())) {
            showProducts(categories[choice - 1].getId());
        }
        else if (choice != 0) {
            std::cout << "Invalid option!\n";
        }
    }
}



void ClientMenu::showProducts(const std::string& categoryId) {

    size_t offset = 0;
    int choice = -1;

    while (choice != 0) {

        std::vector<Product> products = clientManager.getProductsByCategory(categoryId, offset, 20);

        if (products.empty()) {
            std::cout << "No products!\n";
            return;
        }

        std::cout << "\n===== PRODUCTS =====\n";

        for (size_t i = 0; i < products.size(); ++i) {
            std::cout << products[i].getId() << " | "
                      << products[i].getName() << " | "
                      << products[i].getPriceCents() << " cents | "
                      << products[i].getStockQuantity() << " in stock\n";
        }

        std::cout << "\n1. Add to Basket\n";
        std::cout << "2. Next Page\n";
        std::cout << "3. Previous Page\n";
        std::cout << "0. Back\n";

        if (!(std::cin >> choice)) {
            return;
        }

        switch (choice) {

            case 1: addToBasket(); break;

            case 2:
                if (!clientManager.getProductsByCategory(categoryId, offset + 20, 1).empty())
                    offset += 20;
                break;

            case 3:
                if (offset >= 20)
                    offset -= 20;
                break;

            case 0: break;

            default: std::cout << "Invalid option!\n";
        }
    }
}



void ClientMenu::showBasket() {

    int choice = -1;

    while (choice != 0) {

        const std::vector<BasketItem>& items = clientManager.getBasketItems();

        if (items.empty()) {
            std::cout << "Basket is empty!\n";
            return;
        }

        std::cout << "\n===== YOUR BASKET =====\n";

        for (size_t i = 0; i < items.size(); ++i) {

            Product product = clientManager.getProductById(items[i].productId);

            std::cout << product.getName()
                      << " | Quantity: " << items[i].quantity << '\n';
        }

        std::cout << "\n1. Remove Product\n";
        std::cout << "2. Change Quantity\n";
        std::cout << "3. Clear Basket\n";
        std::cout << "0. Back\n";

        if (!(std::cin >> choice)) {
            return;
        }

        switch (choice) {

            case 1: removeFromBasket(); break;
            case 2: changeQuantity(); break;
            case 3: clientManager.clearBasket(); break;
            case 0: break;

            default: std::cout << "Invalid option!\n";
        }
    }
}



void ClientMenu::addToBasket() {

    std::string id;
    int quantity;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    std::cout << "Enter quantity: ";

    if (!(std::cin >> quantity)) {
        return;
    }

    clientManager.addToBasket(id, quantity);

    std::cout << "Product added to basket!\n";
}


void ClientMenu::removeFromBasket() {

    std::string id;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    clientManager.removeFromBasket(id);

    std::cout << "Product removed from basket!\n";

}



void ClientMenu::changeQuantity() {

    std::string id;
    int quantity;

    std::cout << "Enter product ID: ";
    std::cin >> id;

    std::cout << "Enter new quantity: ";

    if (!(std::cin >> quantity)) {
        return;
    }

    clientManager.changeBasketQuantity(id, quantity);

    std::cout << "Quantity updated!\n";


}



void ClientMenu::checkout() {

    Order order = clientManager.checkout();

    std::cout << "\n===== ORDER COMPLETED =====\n";

    std::cout << "Subtotal: " << order.getSubtotal() << " cents\n";
    std::cout << "Discount: " << order.getDiscount() << " cents\n";
    std::cout << "Total: " << order.getFinalPrice() << " cents\n";

    std::cout << "Thank you for your purchase!\n";


}
