// src/Admin.cpp
#include "Admin.h"
#include <iostream>
#include <limits>
#include "UserUtils.h"

Admin::Admin(const std::string& username, const std::string& password, const std::string& name)
    : User(username, password, name) {}

std::string Admin::getRole() const {
    return "admin";
}

std::string Admin::serialize() const {
    return "ADMIN|" + username + "|" + password + "|" + name;
}

void Admin::displayMenu() {
    int choice;
    do {
        std::cout << "\n--- Admin Menu ---\n";
        std::cout << "1. Add Book\n";
        std::cout << "2. Remove Book\n";
        std::cout << "3. List All Books\n";
        std::cout << "4. Issue Book\n";
        std::cout << "5. Return Book\n";
        std::cout << "6. View Issued Books\n";
        std::cout << "0. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: removeBook(); break;
            case 3: listAllBooks(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: viewIssuedBooks(); break;
            case 0: std::cout << "Logging out...\n"; break;
            default: std::cout << "Invalid choice.\n"; break;
        }

    } while (choice != 0);
}

void Admin::addBook() {
    int id, year;
    std::string title, author, publisher;

    std::cout << "Enter Book ID: ";
    std::cin >> id;
    std::cin.ignore();
    std::cout << "Title: ";
    std::getline(std::cin, title);
    std::cout << "Author: ";
    std::getline(std::cin, author);
    std::cout << "Publisher: ";
    std::getline(std::cin, publisher);
    std::cout << "Year: ";
    std::cin >> year;

    Book book(id, title, author, publisher, year);
    if (Library::getInstance().addBook(book)) {
        std::cout << "Book added successfully.\n";
    } else {
        std::cout << "Book with ID " << id << " already exists.\n";
    }
}

void Admin::removeBook() {
    int id;
    std::cout << "Enter Book ID to remove: ";
    std::cin >> id;
    if (Library::getInstance().removeBook(id)) {
        std::cout << "Book removed successfully.\n";
    } else {
        std::cout << "Book not found.\n";
    }
}

void Admin::listAllBooks() {
    Library::getInstance().listAllBooks();
}

void Admin::issueBook() {
    int bookId;
    std::string toUser;
    std::cout << "Enter Book ID to issue: ";
    std::cin >> bookId;
    std::cout << "Enter username to issue to: ";
    std::cin >> toUser;
    // Check if user exists and is a student
    bool found = false;
    std::vector<std::shared_ptr<User>> users = loadUsers(getUserDBPath());
    for (const auto& user : users) {
        if (user->getUsername() == toUser && user->getRole() == "student") {
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "User '" << toUser << "' does not exist or is not a student. Cannot issue book.\n";
        return;
    }
    if (Library::getInstance().issueBook(bookId, toUser)) {
        std::cout << "Book issued successfully.\n";
    } else {
        std::cout << "Failed to issue book.\n";
    }
}

void Admin::returnBook() {
    int bookId;
    std::cout << "Enter Book ID to return: ";
    std::cin >> bookId;
    if (Library::getInstance().returnBook(bookId)) {
        std::cout << "Book returned successfully.\n";
    } else {
        std::cout << "Failed to return book.\n";
    }
}

void Admin::viewIssuedBooks() {
    Library::getInstance().viewIssuedBooks();
}
