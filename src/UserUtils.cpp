#include "UserUtils.h"
#include "Admin.h"
#include "Student.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

std::string getUserDBPath() {
    std::filesystem::path exePath;
#ifdef _WIN32
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    exePath = buffer;
#else
    char buffer[1024];
    ssize_t count = readlink("/proc/self/exe", buffer, sizeof(buffer));
    if (count != -1) {
        exePath = std::string(buffer, count);
    }
#endif
    std::filesystem::path exeDir = exePath.parent_path();
    std::filesystem::path dataDir = exeDir.parent_path() / "data";
    return (dataDir / "users.db").string();
}

std::vector<std::shared_ptr<User>> loadUsers(const std::string& filename) {
    std::vector<std::shared_ptr<User>> users;
    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "Could not open " << filename << " for reading.\n";
        return users;
    }
    std::string line;
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        std::string role, uname, pwd, name;
        std::getline(ss, role, '|');
        std::getline(ss, uname, '|');
        std::getline(ss, pwd, '|');
        std::getline(ss, name, '|');
        if (role == "ADMIN")
            users.push_back(std::make_shared<Admin>(uname, pwd, name));
        else if (role == "STUDENT")
            users.push_back(std::make_shared<Student>(uname, pwd, name));
    }
    return users;
} 