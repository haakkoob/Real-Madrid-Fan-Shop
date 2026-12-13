#include "ClientManager.h"
#include "CategoryRepository.h"
#include "ProductRepository.h"
#include "OrderProcessor.h"


ClientManager::ClientManager(CategoryRepository& categoryRepository, ProductRepository& productRepository, OrderProcessor& orderProcessor) : categoryRepository(categoryRepository), productRepository(productRepository), orderProcessor(orderProcessor) {}


std::vector<Category> ClientManager::getCategory() const {

    return categoryRepository.getAllCategories();
}


std::vector<Product> ClientManager::getProductsByCategroy(const std::string& categroryId, std::size_t offset, std::size_limit) const {

    return productRepository.getProductByCategory(categoryId, offset, limit);

}

Product ClientManager::getProductById(const std::string& id) const {

    return productRepository.getProductById(id);
}


const std::vector<BasketItem>& ClientManager::getBasketItems() const {

    return basket.getItems();
}


void ClientManager::addToBasket(const std::string& id, int quantity) {

    if (quantity <= 0) {

        throw std::inavlid_argument("Invalid quantity");
    }

    Product productRepository.getProductById(id);

    if (product.getStockQuantity() < quantity) {

        throw std::invalid_argument("Not enough stock");
    }

    basket.addItem(id, quantity);
}



void ClientManager::removeFromBasket(const std::string& id) {

    basket.removeItem(id);
}



void ClientManager::changeBasketQuantity(const std::string& id, int quantity) {

    if (quantity <= 0) {
        throw std::invalid_argument("Invalid quantity");
    }

    Product product = productRepository.getProductById(id);

    if (product.getStockQuantity() < quantity) {
        throw std::invalid_argument("Not enough stock");
    }

    basket.changeQuantity(id, quantity);
}


void ClientManager::clearBasket() {

    basket.clear();
}

Order ClientManager::checkout() {

    return orderProcessor.checkout(basket, productRepository);
}
