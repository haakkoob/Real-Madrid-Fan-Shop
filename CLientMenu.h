#pragma once

#include <string>

class ClientManager;

class ClientMenu {

private:

    ClientManager& clientManager;

    void showMenu() const;

    void showCategories();

    void showProducts(const std::string& categoryId);

    void showBasket();

    void addToBasket();

    void removeFromBasket();

    void changeQuantity();

    void checkout();

public:

    explicit ClientMenu(ClientManager& clientManager);

    void run();

};
