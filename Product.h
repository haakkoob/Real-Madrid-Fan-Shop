#pragma once

#include <string>



class Inventory;

class Product {

private:

    friend class Inventory;

    std::string id;
    std::string name;
    std::string categoryId;
    long long priceCents;
    int stockQuantity;

    void changePrice(long long newPrice);
    void addStock(int quantity);
    void removeStock(int quantity);

public:

    Product(

        const std::string& id,
        const std::string& name,
        const std::string& categoryId,
        long long priceCents,
        int stockQuantity

    );

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getCategoryId() const;
    long long getPriceCents() const;
    int getStockQuantity() const;

};


class CategoryManager;

class Category {

private:

    friend class CategoryManager;

    std::string id;
    std::string name;

    void changeName(const std::string& newName);

public:

    Category(const std::string& id, const std::string& name);

    const std::string& getId() const;
    const std::string& getName() const;

};



