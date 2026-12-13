#include "AdminManager.h"
#include "ProductRepository.h"
#include "CategoryRepository.h"
#include "Inventory.h"
#include "Product.h"


AdminManager::AdminManager(ProductRepository& productRepository, CategoryRepository& categoryRepository, Inventory& inventory) : productRepository(productRepository), categoryRepository(categoryRepository), Inventory(inventory) {} 


void AdminManager::addCategory(const std::string& id, const std::string name) {

    Category category(id, name);

    categoryRepository.addCategory(category);

}

void AdminManager::addProduct(const std::string& id, const std::string& name, const std::string& categoryId, long long priceCents, int stockQuantity) {

    Product product(id, name, categoryId, priceCents, stockQuantity);

    productRepository.addProduct(product);

}

void AdminManager::changePrice(const std::string& id, long long newPrice) {

    productRepository.updatePrice(id, newPrice);

}

void AdminManager::addStock(const std::string& id, int quantity) {

    inventory.addQuantity(id, quantity);
}
