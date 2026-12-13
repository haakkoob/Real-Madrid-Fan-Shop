#pragma once

#include <memory>
#include "Order.h"
#include "Discount.h"

class Basket;
class Inventory;
class ProductRepository;

class OrderProcessor {

private:

    std::unique_ptr<DiscountPolicy> discountPolicy;

public:

    explicit OrderProcessor(std::unique_ptr<DiscountPolicy> discount);

    void setDiscountPolicy(std::unique_ptr<DiscountPolicy> discount);

    Order checkout(Basket& basket, ProductRepository& productRepository, Inventory& inventory);

};
