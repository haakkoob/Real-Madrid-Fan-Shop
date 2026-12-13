#include "Discount.h"
#include <stdexcept>


long long NoDiscount::calculateDiscount(long long) const {

    return 0;
}


FixedDiscount::FixedDiscount(long long amount) : amount(amount) {

    if (amount < 0) {

        throw std::invalid_argument("Discount cannot be negative");
    }
}


long long FixedDiscount::calculateDiscount(long long subtotal) const {

    if (amount > subtotal) {

        return subtotal;
    }

    return amount;
}


PercentageDiscount::PercentageDiscount(int percentage) : percentage(percentage) {

    if (percentage < 0 || percentage > 100) {

        throw std::invalid_argument("Invalid percentage");
    }
}


long long PercentageDiscount::calculateDiscount(long long subtotal) const {

    return (subtotal / 100) * percentage +
           ((subtotal % 100) * percentage + 50) / 100;
}

