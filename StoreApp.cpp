#include "StoreApp.h"
#include "Discount.h"

#include <iostream>
#include <iomanip>
#include <iterator>
#include <limits>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <stddef.h>


StoreApp::StoreApp() : orderProcessor(std::make_unique<NoDiscount>()) {

    ProductSeeder seeder;
    seeder.seed(inventory);

    std::string id = "C001";
    baskets.emplace(id, Basket(id));
    activeBasketId = id;
    nextBasketId = 2;
}


void StoreApp::showProducts() const {

    std::cout << "\n===== PRODUCTS =====\n";

    int number = 1;

    for (const auto& entry : inventory.getProducts()) {

        const Product& product = entry.second;

        std::cout << number << ". " << product.getName()
                  << " | " << categoryToString(product.getCategory())
                  << " | Price: " << product.getPriceCents() / 100.0
                  << " | Stock: " << product.getStockQuantity() << '\n';

        ++number;
    }
}


void StoreApp::createBasket() {

    std::ostringstream number;
    number << "C" << std::setw(3) << std::setfill('0') << nextBasketId;
    std::string id = number.str();

    baskets.emplace(id, Basket(id));
    activeBasketId = id;
    ++nextBasketId;

    std::cout << "Basket " << id << " created and selected.\n";
}


void StoreApp::selectBasket() {

    std::cout << "\n===== BASKETS =====\n";

    int number = 1;

    for (const auto& entry : baskets) {

        std::cout << number << ". " << entry.first;

        if (entry.first == activeBasketId) {
            std::cout << " (current)";
        }

        std::cout << '\n';
        ++number;
    }

    int choice;
    std::cout << "Choose basket number: ";

    if (!(std::cin >> choice)) {
        throw std::invalid_argument("Invalid input");
    }

    if (choice < 1 || choice > static_cast<int>(baskets.size())) {
        throw std::out_of_range("Invalid basket number");
    }

    auto it = baskets.begin();
    std::advance(it, choice - 1);

    activeBasketId = it->first;
    std::cout << "Selected basket: " << activeBasketId << '\n';
}


void StoreApp::addToBasket() {

    showProducts();

    int number;
    int quantity;

    std::cout << "Product number: ";

    if (!(std::cin >> number)) {
        throw std::invalid_argument("Invalid input");
    }

    const auto& products = inventory.getProducts();

    if (number < 1 || number > static_cast<int>(products.size())) {
        throw std::out_of_range("Invalid product number");
    }

    std::cout << "Quantity: ";

    if (!(std::cin >> quantity)) {
        throw std::invalid_argument("Invalid input");
    }

    auto it = products.begin();
    std::advance(it, number - 1);

    baskets.at(activeBasketId).addItem(it->first, quantity, inventory);

    std::cout << "Product added to basket.\n";
}


void StoreApp::showBasket() const {

    const Basket& basket = baskets.at(activeBasketId);
    const std::vector<BasketItem>& items = basket.getItems();

    std::cout << "\n===== BASKET " << activeBasketId << " =====\n";

    if (basket.isEmpty()) {
        std::cout << "Basket is empty.\n";
        return;
    }

    for (size_t i = 0; i < items.size(); ++i) {

        const Product& product = inventory.findProduct(items[i].productId);

        std::cout << i + 1 << ". " << product.getName()
                  << " | Quantity: " << items[i].quantity
                  << " | Price: " << product.getPriceCents() / 100.0
                  << " | Total: " << (product.getPriceCents() * items[i].quantity) / 100.0 << '\n';
    }

    std::cout << "Subtotal: " << basket.calculateSubtotal(inventory) / 100.0 << '\n';
}


void StoreApp::removeFromBasket() {

    Basket& basket = baskets.at(activeBasketId);

    if (basket.isEmpty()) {
        std::cout << "Basket is empty.\n";
        return;
    }

    showBasket();

    int number;
    std::cout << "Item number to remove: ";

    if (!(std::cin >> number)) {
        throw std::invalid_argument("Invalid input");
    }

    const std::vector<BasketItem>& items = basket.getItems();

    if (number < 1 || number > static_cast<int>(items.size())) {
        throw std::out_of_range("Invalid item number");
    }

    std::string productId = items[number - 1].productId;

    basket.removeItem(productId);
    std::cout << "Item removed.\n";
}


void StoreApp::changeQuantity() {

    Basket& basket = baskets.at(activeBasketId);

    if (basket.isEmpty()) {
        std::cout << "Basket is empty.\n";
        return;
    }

    showBasket();

    int number;
    int quantity;

    std::cout << "Item number: ";

    if (!(std::cin >> number)) {
        throw std::invalid_argument("Invalid input");
    }

    const std::vector<BasketItem>& items = basket.getItems();

    if (number < 1 || number > static_cast<int>(items.size())) {
        throw std::out_of_range("Invalid item number");
    }

    std::cout << "New quantity: ";

    if (!(std::cin >> quantity)) {
        throw std::invalid_argument("Invalid input");
    }

    basket.changeQuantity(items[number - 1].productId, quantity);
    std::cout << "Quantity updated.\n";
}


void StoreApp::checkout() {

    Basket& basket = baskets.at(activeBasketId);

    std::ostringstream number;
    number << "O" << std::setw(3) << std::setfill('0') << nextOrderId;
    std::string orderId = number.str();

    Order order = orderProcessor.checkout(orderId, basket, inventory, orderManager);

    ++nextOrderId;

    std::cout << "\nOrder " << order.getId() << " completed!\n";
    std::cout << "Subtotal: " << order.getSubtotal() / 100.0 << '\n';
    std::cout << "Discount: " << order.getDiscount() / 100.0 << '\n';
    std::cout << "Total: " << order.getFinalPrice() / 100.0 << '\n';
}


void StoreApp::changeDiscount() {

    std::cout << "\n1. No discount\n";
    std::cout << "2. Fixed discount\n";
    std::cout << "3. Percentage discount\n";
    std::cout << "Choose discount: ";

    int choice;

    if (!(std::cin >> choice)) {
        throw std::invalid_argument("Invalid input");
    }

    if (choice == 1) {

        orderProcessor.setDiscountPolicy(std::make_unique<NoDiscount>());

    } else if (choice == 2) {

        long long amount;
        std::cout << "Fixed discount (cents): ";

        if (!(std::cin >> amount)) {
            throw std::invalid_argument("Invalid input");
        }

        orderProcessor.setDiscountPolicy(std::make_unique<FixedDiscount>(amount));

    } else if (choice == 3) {

        int percentage;
        std::cout << "Percentage (0-100): ";

        if (!(std::cin >> percentage)) {
            throw std::invalid_argument("Invalid input");
        }

        orderProcessor.setDiscountPolicy(std::make_unique<PercentageDiscount>(percentage));

    } else {

        throw std::invalid_argument("Invalid discount choice");
    }

    std::cout << "Discount updated.\n";
}


void StoreApp::showOrders() const {

    const std::map<std::string, Order>& orders = orderManager.getOrders();

    std::cout << "\n===== ORDER HISTORY =====\n";

    if (orders.empty()) {
        std::cout << "No orders yet.\n";
        return;
    }

    int number = 1;

    for (const auto& entry : orders) {

        const Order& order = entry.second;

        std::cout << "\n" << number << ". Order " << order.getId()
                  << " | " << (order.getStatus() == OrderStatus::Completed ? "Completed" : "Cancelled")
                  << " | Total: " << order.getFinalPrice() / 100.0 << '\n';

        const std::vector<OrderItem>& items = order.getItems();

        for (size_t i = 0; i < items.size(); ++i) {

            const Product& product = inventory.findProduct(items[i].productId);

            std::cout << "   " << product.getName()
                      << " x " << items[i].quantity
                      << " | Unit price: " << items[i].priceCents / 100.0 << '\n';
        }

        std::cout << "   Subtotal: " << order.getSubtotal() / 100.0
                  << " | Discount: " << order.getDiscount() / 100.0 << '\n';

        ++number;
    }
}


void StoreApp::cancelOrder() {

    if (orderManager.getOrders().empty()) {
        std::cout << "No orders to cancel.\n";
        return;
    }

    showOrders();

    int number;
    std::cout << "Order number to cancel: ";

    if (!(std::cin >> number)) {
        throw std::invalid_argument("Invalid input");
    }

    const auto& orders = orderManager.getOrders();

    if (number < 1 || static_cast<size_t>(number) > orders.size()) {
        throw std::out_of_range("Invalid order number");
    }

    auto it = orders.begin();
    std::advance(it, number - 1);

    orderManager.cancelOrder(it->first, inventory);
    std::cout << "Order " << it->first << " cancelled.\n";
}


void StoreApp::showSummary() const {

    int completed = 0;
    int cancelled = 0;
    long long revenue = 0;

    for (const auto& entry : orderManager.getOrders()) {

        const Order& order = entry.second;

        if (order.getStatus() == OrderStatus::Completed) {

            ++completed;
            revenue += order.getFinalPrice();

        } else {

            ++cancelled;
        }
    }

    std::cout << "\n===== STORE SUMMARY =====\n";
    std::cout << "Products: " << inventory.getProducts().size() << '\n';
    std::cout << "Completed orders: " << completed << '\n';
    std::cout << "Cancelled orders: " << cancelled << '\n';
    std::cout << "Revenue: " << revenue / 100.0 << '\n';
}


void StoreApp::run() {

    std::cout << std::fixed << std::setprecision(2);

    while (true) {

        std::cout << "\n======== MY STORE ========\n";
        std::cout << "Active basket: " << activeBasketId << '\n';
        std::cout << "1. View products\n";
        std::cout << "2. Add to basket\n";
        std::cout << "3. View basket\n";
        std::cout << "4. Edit basket\n";
        std::cout << "5. Checkout\n";
        std::cout << "6. Baskets (create/select)\n";
        std::cout << "7. Discount\n";
        std::cout << "8. Orders (history/cancel)\n";
        std::cout << "9. Store summary\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose: ";

        int choice;

        if (!(std::cin >> choice)) {

            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {

            if (choice == 0) {
                return;
            }

            switch (choice) {

                case 1:
                    showProducts();
                    break;

                case 2:
                    addToBasket();
                    break;

                case 3:
                    showBasket();
                    break;

                case 4: {
                    int action;
                    std::cout << "1. Remove item  2. Change quantity\nChoose: ";
                    if (!(std::cin >> action)) throw std::invalid_argument("Invalid input");
                    if (action == 1) removeFromBasket();
                    else if (action == 2) changeQuantity();
                    else std::cout << "Invalid choice.\n";
                    break;
                }

                case 5:
                    checkout();
                    break;

                case 6: {
                    int action;
                    std::cout << "1. Create basket  2. Select basket\nChoose: ";
                    if (!(std::cin >> action)) throw std::invalid_argument("Invalid input");
                    if (action == 1) createBasket();
                    else if (action == 2) selectBasket();
                    else std::cout << "Invalid choice.\n";
                    break;
                }

                case 7:
                    changeDiscount();
                    break;

                case 8: {
                    int action;
                    std::cout << "1. Order history  2. Cancel order\nChoose: ";
                    if (!(std::cin >> action)) throw std::invalid_argument("Invalid input");
                    if (action == 1) showOrders();
                    else if (action == 2) cancelOrder();
                    else std::cout << "Invalid choice.\n";
                    break;
                }

                case 9:
                    showSummary();
                    break;

                default:
                    std::cout << "Invalid choice.\n";
            }

        } catch (const std::exception& e) {

            std::cout << "Error: " << e.what() << '\n';

            if (std::cin.eof()) {
                return;
            }

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
}

