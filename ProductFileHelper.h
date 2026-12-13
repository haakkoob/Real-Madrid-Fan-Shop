#pragma once

#include "Product.h"
#include "Order.h"
#include <string>
#include <vector>
#include <iosfwd>

namespace ProductFileHelper {

    Product readProduct(const std::string& line);

    void writeProduct(std::ostream& file, const Product& product);

    bool productExists(const std::string& fileName, const std::string& id);

    void updateProduct(const std::string& fileName, const std::string& id, long long value, bool isPrice);

    void purchaseItems(const std::string& fileName, const std::vector<OrderItem>& items);
}


