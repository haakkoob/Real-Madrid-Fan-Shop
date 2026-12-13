#pragma once

#include <string>
#include <map>

#include "Inventory.h"
#include "Basket.h"
#include "OrderProcessor.h"


class StoreApp {

private:

    Inventory inventory;
    OrderManager orderManager;
    OrderProcessor orderProcessor;

    std::map<std::string, Basket> baskets;

    std::string activeBasketId;

    int nextBasketId = 1;
    int nextOrderId = 1;


    void showProducts() const;

    void createBasket();

    void selectBasket();

    void addToBasket();

    void showBasket() const;

    void removeFromBasket();

    void changeQuantity();

    void checkout();

    void changeDiscount();

    void showOrders() const;

    void cancelOrder();

    void showSummary() const;


public:

    StoreApp();

    void run();

};

