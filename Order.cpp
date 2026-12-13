#include "Order.h"
#include <stdexcept>


Order::Order(
    const std::vector<OrderItem>& items,
    long long subtotal,
    long long discount)
    : items(items),
      subtotal(subtotal),
      discount(discount),
      finalPrice(subtotal - discount)
{
}


const std::vector<OrderItem>& Order::getItems() const {
    return items;
}

long long Order::getSubtotal() const {
    return subtotal;
}

long long Order::getDiscount() const {
    return discount;
}

long long Order::getFinalPrice() const {
    return finalPrice;

}


