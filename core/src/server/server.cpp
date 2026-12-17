#include <cstring>
#include <iostream>
#include <atomic>
#include <csignal>
#include <fstream>

// Unix.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/un.h>

#include <server.h>

#include <cerrno>
#include <string>

namespace {
	std::atomic<bool> g_running{true};

	void on_shutdown_signal(int) {
	    g_running.store(false);
	}
} // namespace

int server::Service() {
    std::error_code ec;
    const std::filesystem::path repos_root = data_dir / "repos";
    
    // Criação da pasta base em /var/lib/meu_vcs/repos
    std::filesystem::create_directories(repos_root, ec);
    if (ec) {
        std::cerr << "Error to create " << repos_root << " (Run as root?): " << ec.message() << "\n";
        return 1;
    }

    constexpr uint16_t port = 8080;

    int server_fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "socket() failure: " << std::strerror(errno) << "\n";
        return 1;
    }

    int opt = 1;
    if (::setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt(SO_REUSEADDR) failure: " << std::strerror(errno) << "\n";
        ::close(server_fd);
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    
    // Aceita conexões de qualquer interface de rede (IP local, LAN, Docker etc.)
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (::bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "bind() failure: " << std::strerror(errno) << "\n";
        ::close(server_fd);
        return 1;
    }

    if (::listen(server_fd, 16) < 0) {
        std::cerr << "listen() failure: " << std::strerror(errno) << "\n";
        ::close(server_fd);
        return 1;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // std::cout << "\n\nServer listening on port 8080...\n";
    struct sigaction sa{};
    sa.sa_handler = on_shutdown_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGTERM, &sa, nullptr);
    sigaction(SIGINT, &sa, nullptr);
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    std::cout << "Server listening on port " << port << "\n";
    while (g_running.load()) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = ::accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);

        if (client_fd < 0) {
            if (errno == EINTR) continue;
            std::cerr << "accept() failure: " << std::strerror(errno) << "\n";
            break;
        }

        char client_ip[INET_ADDRSTRLEN]{};
        ::inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

        char buf[1024];
        ssize_t n = ::read(client_fd, buf, sizeof(buf) - 1);

        if (n > 0) {
            buf[n] = '\0';
            std::string reply = process_command(std::string(buf), repos_root);
            ::write(client_fd, reply.data(), reply.size());
        }

        ::close(client_fd);
    }

    ::close(server_fd);
    return 0;

} // Service();

bool server::validRepositoryName(const std::string& name) {
    if (name.empty() || name.size() > 64) return false;
    for (char c : name) {
        const bool ok = (c >= 'a' && c <= 'z') ||
                        (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') ||
                        c == '-' || c == '_';
        if (!ok) return false;
    }

    return true;
} // validRepositoryName();

std::string server::process_command(const std::string& line, const std::filesystem::path& repos_root) {
    const std::string prefix = "CREATE ";
    if (line.rfind(prefix, 0) != 0) {
        return "ERR Invalid command. Use: CREATE <repo_name>\n";
    }

    std::string repo_name = line.substr(prefix.size());
    while (!repo_name.empty() && (repo_name.back() == '\n' || repo_name.back() == '\r')) {
        repo_name.pop_back();
    }

    if (!validRepositoryName(repo_name)) {
        return "ERR Invalid repository name (use only letters, numbers, '-' or '_')\n";
    }

    std::error_code ec;
    const std::filesystem::path target = repos_root / repo_name;

    if (std::filesystem::exists(target, ec)) {
        return "ERR repository already exists\n";
    }

    if (!std::filesystem::create_directories(target / "data", ec) ||
        !std::filesystem::create_directories(target / "data/chunks", ec) || ec) {
        return std::string("ERR failed to create repository: ") + ec.message() + "\n";
    }
    
    std::filesystem::path Path_Repo_File = target / "repo_meta.json";

    if (!std::filesystem::exists(target / "repo_meta.json")) {	
	std::ofstream Repo_File(Path_Repo_File);
	if (Repo_File.is_open()) {
	Repo_File << "Repo:\t.\n";
	Repo_File.close();
	}
    }

    return "OK created on " + target.string() + "\n";
} // process_command();