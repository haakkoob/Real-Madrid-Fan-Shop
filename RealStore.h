#pragma once

#include <chrono>

class StoreApp {

private:

    std::chrono::steady_clock::time_point lockUntil{};

    void showMenu() const;
    bool adminLogin();

public:

    void run();
};
