#include "CategoryRepository.h"


CategoryRepository::CategoryRepository(const std::string& fileName): fiileName(fileName) {}

void CategoryRepository::addCategory(const Category& category) {

      std::ifstream input(fileName);

    std::string id;
    std::string name;

    while (std::getline(input, id, '|') && std::getline(input, name)) {
    
        if (id == category.getId()) {

            throw std::runtime_error("Category ID already exists");
        }
    }

    std::ofstream file(fileName, std::ios::app);

    if (!file) {

        throw std::runtime_error("Cannot open categories file");
    }

    file << category.getId() << '|'
         << category.getName() << '\n';

    if (!file) {

        throw std::runtime_error("Failed to write category");

    }
}


std::vector<Category> CategoryRepository::getAllCategories() const {

    std::vector<Category> categories;

    std::ifstream file(fileName);

    if (!file) {

        throw std::runtime_error ("Cannot open categories file");
    }

    std::string id;
    std::string name;

    while (std::getLine(file, id, '|') && std::getline(file, name) {

            categories.emplace_back (id, name));
    }

    return categories;
}
