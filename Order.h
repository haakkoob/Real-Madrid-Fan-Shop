#pragma once

#include <string>
#include <vector>

class OrderItem {

public:

    std::string productId;
    int quantity;
    long long priceCents;

};

class Order {

private:

    std::vector<OrderItem> items;
    long long subtotal;
    long long discount;
    long long finalPrice;

public:

    Order(const std::vector<OrderItem>& items, long long subtotal, long long discount);

    const std::vector<OrderItem>& getItems() const;

    long long getSubtotal() const;

    long long getDiscount() const;

    long long getFinalPrice() const;

};
