#include "ProductRepository.h"
#include "ProductFileHelper.h"
#include <fstream>
#include <stdexcept>


ProductRepository::ProductRepository(const std::string& fileName) : fileName(fileName) {

    std::ofstream file(fileName, std::ios::app);

    if (!file) {
        throw std::runtime_error("File error");
    }
}


void ProductRepository::addProduct(const Product& product) {

    if (ProductFileHelper::productExists(fileName, product.getId())) {
        throw std::runtime_error("Duplicate ID");
    }

    std::ofstream file(fileName, std::ios::app);

    if (!file) {
        throw std::runtime_error("File error");
    }

    ProductFileHelper::writeProduct(file, product);
    file.close();

    if (!file) {
        throw std::runtime_error("File write error");
    }
}


std::vector<Product> ProductRepository::getProductsByCategory(const std::string& categoryId, std::size_t offset, std::size_t limit) const {

    std::vector<Product> products;
    std::ifstream file(fileName);
    std::string line;

    if (!file) {
        throw std::runtime_error("File error");
    }

    while (products.size() < limit && std::getline(file, line)) {

        Product p = ProductFileHelper::readProduct(line);

        if (p.getCategoryId() != categoryId) {
            continue;
        }

        if (offset > 0) {
            --offset;
        }
        else {
            products.push_back(p);
        }
    }

    if (file.bad()) {
        throw std::runtime_error("File read error");
    }

    return products;
}


void ProductRepository::updateProduct(const std::string& id, long long value, bool isPrice) {

    ProductFileHelper::updateProduct(fileName, id, value, isPrice);
}


void ProductRepository::updatePrice(const std::string& id, long long newPrice) {

    updateProduct(id, newPrice, true);
}


void ProductRepository::updateStock(const std::string& id, int quantity) {

    updateProduct(id, quantity, false);
}


Product ProductRepository::getProductById(const std::string& id) const {

    std::ifstream file(fileName);

    if (!file) {
        throw std::runtime_error("File error");
    }

    std::string line;

    while (std::getline(file, line)) {

        Product product = ProductFileHelper::readProduct(line);

        if (product.getId() == id) {
            return product;
        }
    }

    if (file.bad()) {
        throw std::runtime_error("File read error");
    }

    throw std::out_of_range("Product not found");
}


void ProductRepository::purchaseItems(const std::vector<OrderItem>& items) {

    ProductFileHelper::purchaseItems(fileName, items);
}

