#pragma once

#include <filesystem>
#include <string>

#include <version.h>

class server {
public:
    int Service();
    void createStructure();

private:
    const std::filesystem::path base_dir = "/var/lib";
    const std::string_view program = PROJECT_NAME;
    const std::filesystem::path data_dir = base_dir / program;
    const std::string sock_path = "/run/toryshark/toryshark.sock";

    bool validRepositoryName(const std::string& name);
    std::string process_command(const std::string& line, const std::filesystem::path& repos_root);

};