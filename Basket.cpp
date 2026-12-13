#include "Basket.h"
#include "Inventory.h"
#include <stdexcept>
#include <stddef.h>



const std::vector <BasketItem>& Basket::getItems() const {

    return items;
}

void Basket::addItem (const std::string& productId, int quantity) {

    if (quantity <= 0) {

        throw std::invalid_argument("Quantity must be positive");
    }

    for (size_t = 0; i < items.size(); ++i) {

        if (items[i].productId == productId) {

            itmes[i].quantity += quantity;
            return;
        }
    }

    items.push_back({productId, quantity});
}


void Basket::removeItem (const std::string& productId) {

    for (size_t i = 0; i < items.size(); ++i) {

          if (items[i].productId == productId) {

             items.erase(items.begin() + i);
             return;
             }
       }

 
       throw std::out_of_range("Item not found in basket");
}


void Basket::changeQuantity (const std::string& productId, int quantity) {

        if (quantity <= 0) {

            throw std::invalid_argument ("Invalid quantity");
        }

        for (size_t i = 0; i < items.size(); ++i) {

            if (items[i].productId == productId) {

                items[i].quantity = quantity;
                return;
            }
        }

        throw std::out_of_range ("Item not found in basket");
}


bool Basket::isEmpty() const {

    return items.empty();

}

void Basket::clear() {

    items.clear();
}

