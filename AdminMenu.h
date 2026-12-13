#pragma once

class AdminManager;

class AdminMenu {

private:

    AdminManager& adminManager;

    void showMenu() const;

    void addCategory();
    void addProduct();
    void changePrice();
    void addStock();

public:

    explicit AdminMenu(AdminManager& adminManager);

    void run();
};
