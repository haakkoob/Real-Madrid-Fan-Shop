#include "Product.h"
#include <stdexcept>



Product::Product (

        const std::string& id,
        const std::string& name,
        const std::string& categoryId,
        long long priceCents,
        int stockQuantity

    )

        : id(id),
          name(name),
          categoryId(categoryId),
          priceCents(priceCents),
          stockQuantity(stockQuantity)

     {
     
if (categoryId.empty()) {

    throw std::invalid_argument("Category ID cannot be empty");
}

if (id.empty()) {

    throw std::invalid_argument("Product ID cannot be empty");

}

if (name.empty()) {

    throw std::invalid_argument("Product name cannot be empty");
}

if (priceCents < 0) {

    throw std::invalid_argument("Price cannot be negative");

}

if (stockQuantity < 0) {

    throw std::invalid_argument("Stock cannot be negative");

}


}



const std::string& Product::getId() const {

    return id;
}

const std::string& Product::getName() const {

    return name;
}

const std::string& Product::getCategoryId() const {

    return categoryId;
}

long long Product::getPriceCents() const {

    return priceCents;

}

int Product::getStockQuantity() const {

    return stockQuantity;
}


void Product::changePrice(long long newPrice) {

    if (newPrice < 0) {

        throw std::invalid_argument("Price cannot be negative");
    }

    priceCents = newPrice;

}


void Product::addStock(int quantity) {

    if (quantity <= 0) {

        throw std::invalid_argument("Quantity must be positive");
    }

    stockQuantity += quantity;

}

void Product::removeStock(int quantity) {

    if (quantity <= 0) {

        throw std::invalid_argument("Quantity must be positive");
    }

    if (quantity > stockQuantity) {

        throw std::runtime_error("Insuffcient stock");
    }

    stockQuantity -= quantity;

}




Category::Category(const std::string& id, const std::string& name) : id(id), name(name) {

    if (id.empty()) {

        throw std::invalid_argument("Category ID cannot be empty");

    }

    if (name.empty()) {

        throw std::invalid_argument("Category name cannot be empty");

    }

}



const std::string& Category::getId() const {

    return id;

}

const std::string& Category::getName() const {

    return name;

}

void Category::changeName(const std::string& newName) {

    if (newName.empty()) {

        throw std::invalid_argument("Category name cannot be empty");

    }

    name = newName;

}

