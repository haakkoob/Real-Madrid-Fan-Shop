#pragma once

#include <string>

class ProductRepository;
class CategoryRepository;
class Inventory;

class AdminManager {

private:

    ProductRepository& productRepository;
    CategoryRepository& categoryRepository;
    Inventory& inventory;

public:

    AdminManager(ProductRepository& productRepository, CategoryRepository& categoryRepository, Inventory& inventory);

    void addCategory(const std::string& id, const std::string& name);

    void addProduct(const std::string& id, const std::string& name, const std::string& categoryId, long long priceCents, int stockQuantity);

    void changePrice(const std::string& id, long long newPrice);

    void addStock(const std::string& id, int quantity);

};
