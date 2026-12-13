#pragma once

#include <string>

class ProductRepository;

class Inventory {

private:

    ProductRepository& repository;

public:

    explicit Inventory(ProductRepository& repository);

    void addQuantity(const std::string& id, int quantity);
    void removeQuantity(const std::string& id, int quantity);


};
