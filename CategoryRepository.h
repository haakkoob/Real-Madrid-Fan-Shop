#pragma once

#include "Category.h"
#include <string>
#include <vector>

class CategoryRepository {

private:

    std::string fileName;

public:

    explicit CategoryRepository(const std::string& fileName);

    void addCategory(const Category& category);

    std::vector<Category> getAllCategories() const;


};
