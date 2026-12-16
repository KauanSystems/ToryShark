#include <cstring>
#include <iostream>
#include <filesystem>
#include <fstream>

#include <version.h>
#include <server.h>

void server::createStructure() {
    const std::filesystem::path data_dir = "/var/lib/toryshark";

    if (!std::filesystem::exists("/var/lib/toryshark/")) {
        std::filesystem::create_directory("/var/lib/toryshark/");
        std::filesystem::create_directory("/var/lib/toryshark/repos/");
        std::filesystem::create_directory("/var/lib/toryshark/users/");
        
        std::filesystem::path Path_Repo_File = "/var/lib/toryshark/meta.json";
            
        std::ofstream Repo_File(Path_Repo_File);
        if (Repo_File.is_open()) {
            Repo_File << "Repo:\t.\n";
            Repo_File.close();
        }

        std::string Current_Path = std::filesystem::current_path().string();

        std::cout
            << "\nInitialized empty "
            << PROJECT_NAME
            << " repository in "
            << Current_Path
            << "/."
            << PROJECT_NAME << "/\n\n"
            << PROJECT_NAME
            << " initialized successfully.\n\n";

	} else {
        std::string File_Path = "/var/lib/toryshark/";

        std::cout
            << "\nAlways Initialized "
            << PROJECT_NAME
            << " repository in "
            << File_Path
            << "/."
            << PROJECT_NAME << "/\n\n";
	} // else.

} // createStructure();