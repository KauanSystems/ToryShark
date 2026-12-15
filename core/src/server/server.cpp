#include <cstring>
#include <iostream>
#include <atomic>
#include <csignal>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <server.h>

namespace {
	std::atomic<bool> g_running{true};

	void on_shutdown_signal(int) {
	    g_running.store(false);
	}
} // namespace

int server::Service() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 1) < 0) {
        std::perror("listen");
        close(server_fd);
        return 1;
    }

    std::cout << "\n\nServer listening on port 8080...\n";
    struct sigaction sa{};
    sa.sa_handler = on_shutdown_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGTERM, &sa, nullptr);
    sigaction(SIGINT, &sa, nullptr);

    std::cout << "Service started. Awaiting events...\n\n";
    while (g_running.load()) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            std::perror("accept");
            continue;
        }

        // I. Server send.
        const char* msg = "Server hello client++!\n";
        send(client_fd, msg, std::strlen(msg), 0);

        // II. Server receves.
        char buffer[1024]{};
        ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::cout << "Client: " << buffer << std::endl;
        }

        close(client_fd);
    }

    close(server_fd);
    std::cout << "\n\nSignal received. Closing resources safely....\n";
    std::cout << "Service ended.\n\n";

    return 0;
} // Service();