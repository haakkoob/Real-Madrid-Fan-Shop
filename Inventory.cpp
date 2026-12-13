#include "Inventory.h"
#include "ProductRepository.h"
#include <stdexcept>


Inventory::Inventory(ProductRepository& repository)
    : repository(repository) {
}


void Inventory::addQuantity(const std::string& id, int quantity) {

    if (quantity <= 0) {

        throw std::invalid_argument("Invalid quantoity");
    }

    repository.updateStock(id, quantity);

}

void Inventory::removeQuantity(const std::string& id, int quantity) {

    if (quantity <= 0) {

        throw std::invalid_argument("Invalid quantity");
    }

    repository.updateStock(id, -quantity);

}

/*

bool Inventory::hasEnoughStock(const std::string& id, int quantity) const {

    if (quantity <= 0) {

        throw std::invalid_argument("Quantity must be positive");

    }

    Product product = repository.findProduct(id);

    return product.getStockQuantity() >= quantity;

}
*/
