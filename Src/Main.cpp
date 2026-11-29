// This file was created by Pavel Brazda - BRA0241

#include "Application.h"

int main() {
    Application* app = Application::getInstance();

    try {
        app->init(1600, 900, "ZPG Project");
        app->setupManagers();
        app->setupCallbacks();
        app->run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}