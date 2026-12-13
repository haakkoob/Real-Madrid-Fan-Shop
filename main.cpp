#include "RealStore.h"

#include <iostream>
#include <exception>

int main() {

    try {

        StoreApp app;
        app.run();

    }

    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
