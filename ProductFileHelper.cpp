
void writeProduct(std::ostream& file, const Product& p) {

    file << p.getId() << "|"
         << p.getName() << "|"
         << p.getCategoryId() << "|"
         << p.getPriceCents() << "|"
         << p.getStockQuantity() << "\n";
}


bool productExists(const std::string& fileName, const std::string& id) {

    std::ifstream file(fileName);

    if (!file) {
        throw std::runtime_error("File error");
    }

    std::string line;

    while (std::getline(file, line)) {

        if (readProduct(line).getId() == id) {
            return true;
        }
    }

    if (file.bad()) {
        throw std::runtime_error("File read error");
    }

    return false;
}


void updateProduct(const std::string& fileName, const std::string& id, long long value, bool isPrice) {

    std::ifstream input(fileName);

    if (!input) {
        throw std::runtime_error("File error");
    }

    std::string temp = fileName + ".tmp";
    std::ofstream output(temp);

    if (!output) {
        throw std::runtime_error("File error");
    }

    try {

        if (!copyProducts(input, output, id, value, isPrice)) {
            throw std::out_of_range("Product not found");
        }

        finishUpdate(input, output, temp, fileName);
    }
    catch (...) {

        input.close();
        output.close();
        std::remove(temp.c_str());
        throw;
    }
}


void purchaseItems(const std::string& fileName, const std::vector<OrderItem>& items) {

    validateItems(items);

    std::ifstream input(fileName);

    if (!input) {
        throw std::runtime_error("File error");
    }

    std::string temp = fileName + ".tmp";
    std::ofstream output(temp);

    if (!output) {
        throw std::runtime_error("File error");
    }

    try {

        copyPurchasedProducts(input, output, items);
        finishUpdate(input, output, temp, fileName);
    }
    catch (...) {

        input.close();
        output.close();
        std::remove(temp.c_str());
        throw;
    }
}

}

