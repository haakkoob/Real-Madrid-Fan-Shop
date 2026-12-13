#pragma once

#include "Product.h"
#include "Order.h"
#include <string>
#include <vector>
#include <cstddef>

class ProductRepository {

private:

    std::string fileName;

    void updateProduct(const std::string& id, long long value, bool isPrice);

public:

    ProductRepository(const std::string& fileName);

    void addProduct(const Product& product);

    std::vector<Product> getProductsByCategory(const std::string& categoryId, std::size_t offset, std::size_t limit) const;

    void updatePrice(const std::string& id, long long newPrice);

    void updateStock(const std::string& id, int quantity);

    Product getProductById(const std::string& id) const;

    void purchaseItems(const std::vector<OrderItem>& items);
};

