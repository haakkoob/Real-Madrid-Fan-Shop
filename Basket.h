#pragma once

#include <string>
#include <vector>


class BasketItem {

public:

    std::string productId;
    int quantity;

};


class Basket {

private:

  
    std::vector<BasketItem> items;

public:

    const std::vector<BasketItem>& getItems() const;

    void addItem(const std::string& productId, int quantity);

    void removeItem(const std::string& productId);

    void changeQuantity(const std::string& productId, int quantity);

    bool isEmpty() const;

    void clear();

    
};
