#include <application.h>

#include <registry.h>
#include <server.h>

int application::run(int argc, char* argv[]) {
    if (argc <= 1) {
        mainLoop();
        return 0;
    }

    return Program::Dispatch(argc, argv);
}

int application::mainLoop() {
    server s;
    s.createStructure();
    s.Service();

    return 0;
}