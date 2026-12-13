#include "OrderProcessor.h"
#include "Inventory.h"
#include "Basket.h"
#include <stdexcept>
#include <utility>
#include <stddef.h>


Order OrderProcessor::checkout(Basket& basket, ProductRepository& repository) {

    if (basket.isEmpty()) {
        throw std::invalid_argument("Basket is empty");
    }

    const std::vector<BasketItem>& items = basket.getItems();

    std::vector<OrderItem> orderItems;
    long long subtotal = 0;

    for (size_t i = 0; i < items.size(); ++i) {

        Product product = repository.getProductById(items[i].productId);

        if (items[i].quantity <= 0 ||
            product.getStockQuantity() < items[i].quantity) {
            throw std::invalid_argument("Not enough stock");
        }

        long long price = product.getPriceCents();

        orderItems.push_back({items[i].productId, items[i].quantity, price});

        subtotal += price * items[i].quantity;
    }

    Order order(orderItems, subtotal, 0);

    repository.purchaseItems(orderItems);

    basket.clear();

    return order;
}
