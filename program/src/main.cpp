#include <iostream>
#include <exception>

#include <application.h>

int main(int argc, char* argv[]) {
    try {
        application app;
        app.run();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;

    } catch (...) {
        std::cerr << "Fatal Error Unknown.\n";
        return 1;
    }
    
    return 0;
}