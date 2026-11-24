/**
 * Vengine main.cpp
 * Created by Victor Liu on 11/23/26.
 */

#include <iostream>
#include "application.h"

int main() {
    try {
        Vengine::Application app;
        app.run();
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
