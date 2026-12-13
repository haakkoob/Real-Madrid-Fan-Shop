#pragma once

#include "Basket.h"
#include "Order.h"
#include "Product.h"
#include "Category.h"
#include <string>
#include <vector>
#include <cstddef>

class CategoryRepository;
class ProductRepository;
class OrderProcessor;

class ClientManager {

private:

    CategoryRepository& categoryRepository;
    ProductRepository& productRepository;
    OrderProcessor& orderProcessor;

    Basket basket;

public:

    ClientManager(CategoryRepository& categoryRepository, ProductRepository& productRepository, OrderProcessor& orderProcessor);

    std::vector<Category> getCategories() const;

    std::vector<Product> getProductsByCategory(const std::string& categoryId, std::size_t offset, std::size_t limit) const;

    Product getProductById(const std::string& id) const;

    const std::vector<BasketItem>& getBasketItems() const;

    void addToBasket(const std::string& id, int quantity);

    void removeFromBasket(const std::string& id);

    void changeBasketQuantity(const std::string& id, int quantity);

    void clearBasket();

    Order checkout();

};
