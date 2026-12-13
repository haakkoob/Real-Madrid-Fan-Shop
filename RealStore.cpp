#include "RealStore.h"

#include "CategoryRepository.h"
#include "ProductRepository.h"
#include "Inventory.h"
#include "OrderProcessor.h"
#include "AdminManager.h"
#include "ClientManager.h"
#include "AdminMenu.h"
#include "ClientMenu.h"

#include <iostream>
#include <string>


void StoreApp::showMenu() const {

    std::cout << "\n===== REAL MADRID FAN SHOP =====\n";
    std::cout << "1. Client\n";
    std::cout << "2. Admin\n";
    std::cout << "3. Exit\n";
    std::cout << "Choose option: ";
}


bool StoreApp::adminLogin() {

    if (std::chrono::steady_clock::now() < lockUntil) {
        std::cout << "Admin is locked!\n";
        return false;
    }

    std::string password;

    for (int i = 0; i < 3; ++i) {

        std::cout << "Enter password: ";

        if (!(std::cin >> password)) {
            return false;
        }

        if (password == "aporla15") {
            std::cout << "Login successful!\n";
            return true;
        }

        std::cout << "Wrong password!\n";
    }

    lockUntil = std::chrono::steady_clock::now()
              + std::chrono::minutes(1);

    std::cout << "Admin locked for 1 minute!\n";

    return false;
}


void StoreApp::run() {

    CategoryRepository categoryRepository("categories.dat");
    ProductRepository productRepository("products.dat");

    Inventory inventory(productRepository);
    OrderProcessor orderProcessor;

    AdminManager adminManager(
        productRepository,
        categoryRepository,
        inventory
    );

    ClientManager clientManager(
        categoryRepository,
        productRepository,
        orderProcessor
    );

    AdminMenu adminMenu(adminManager);
    ClientMenu clientMenu(clientManager);

    int choice = 0;

    while (choice != 3) {

        showMenu();

        if (!(std::cin >> choice)) {
            return;
        }

        switch (choice) {

            case 1:
                clientMenu.run();
                break;

            case 2:
                if (adminLogin()) {
                    adminMenu.run();
                }
                break;

            case 3:
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Invalid option!\n";
        }
    }
}

