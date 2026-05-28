// main.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <sstream>
#include "Admin.h"
#include "Student.h"
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "UserUtils.h"

void saveUser(const std::shared_ptr<User>& user, const std::string& filename) {
    // Ensure the directory exists
    std::filesystem::path filePath(filename);
    std::filesystem::create_directories(filePath.parent_path());
    std::ofstream fout(filename, std::ios::app);
    if (!fout) {
        std::cerr << "Could not open " << filename << " for writing.\n";
        return;
    }
    fout << user->serialize() << "\n";
}

std::shared_ptr<User> authenticate(const std::vector<std::shared_ptr<User>>& users,
                                   const std::string& uname, const std::string& pwd) {
    for (const auto& user : users) {
        if (user->getUsername() == uname && user->checkPassword(pwd)) {
            return user;
        }
    }
    return nullptr;
}

void registerUser(std::vector<std::shared_ptr<User>>& users, const std::string& filename) {
    std::string uname, pwd, name;
    std::cout << "Username: ";
    std::cin >> uname;
    std::cout << "Password: ";
    std::cin >> pwd;
    std::cin.ignore();
    std::cout << "Full Name: ";
    std::getline(std::cin, name);

    // Only allow student registration
    std::shared_ptr<User> user = std::make_shared<Student>(uname, pwd, name);
    users.push_back(user);
    saveUser(user, filename);
    std::cout << "Student registered successfully.\n";
}

int main() {
    const std::string userDB = getUserDBPath();
    std::vector<std::shared_ptr<User>> users = loadUsers(userDB);

    // Ensure admin user exists
    bool adminExists = false;
    for (const auto& user : users) {
        if (user->getRole() == "admin" && user->getUsername() == "hari") {
            adminExists = true;
            break;
        }
    }
    if (!adminExists) {
        std::shared_ptr<User> admin = std::make_shared<Admin>("hari", "2324", "Lakshman");
        users.push_back(admin);
        saveUser(admin, userDB);
    }

    int choice;
    do {
        std::cout << "\n--- Library Management System ---\n";
        std::cout << "1. Login\n";
        std::cout << "2. Register\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::string uname, pwd;
            std::cout << "Username: ";
            std::cin >> uname;
            std::cout << "Password: ";
            std::cin >> pwd;
            std::shared_ptr<User> user = authenticate(users, uname, pwd);
            if (user) {
                std::cout << "Welcome, " << user->getName() << " (" << user->getRole() << ")\n";
                user->displayMenu();
            } else {
                std::cout << "Login failed.\n";
            }
        } else if (choice == 2) {
            registerUser(users, userDB);
        } else if (choice != 0) {
            std::cout << "Invalid option.\n";
        }

    } while (choice != 0);

    std::cout << "Exiting Library System.\n";
    return 0;
}
