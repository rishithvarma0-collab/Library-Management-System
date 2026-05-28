// src/Student.cpp
#include "Student.h"
#include <iostream>
#include <limits>

Student::Student(const std::string& username, const std::string& password, const std::string& name)
    : User(username, password, name) {}

std::string Student::getRole() const {
    return "student";
}

std::string Student::serialize() const {
    return "STUDENT|" + username + "|" + password + "|" + name;
}

void Student::displayMenu() {
    int choice;
    do {
        std::cout << "\n--- Student Menu ---\n";
        std::cout << "1. Search Book\n";
        std::cout << "2. Borrow Book\n";
        std::cout << "3. Return Book\n";
        std::cout << "4. View My Borrowed Books\n";
        std::cout << "0. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: searchBook(); break;
            case 2: borrowBook(); break;
            case 3: returnBook(); break;
            case 4: viewMyBooks(); break;
            case 0: std::cout << "Logging out...\n"; break;
            default: std::cout << "Invalid choice.\n"; break;
        }

    } while (choice != 0);
}

void Student::searchBook() {
    std::string keyword;
    std::cin.ignore();
    std::cout << "Enter keyword (title or author): ";
    std::getline(std::cin, keyword);
    Library::getInstance().searchBooks(keyword);
}

void Student::borrowBook() {
    int bookId;
    std::cout << "Enter Book ID to borrow: ";
    std::cin >> bookId;
    if (Library::getInstance().issueBook(bookId, username)) {
        std::cout << "Book borrowed successfully.\n";
    } else {
        std::cout << "Unable to borrow. Book might be unavailable or already issued.\n";
    }
}

void Student::returnBook() {
    int bookId;
    std::cout << "Enter Book ID to return: ";
    std::cin >> bookId;
    if (Library::getInstance().returnBook(bookId, username)) {
        std::cout << "Book returned successfully.\n";
    } else {
        std::cout << "Failed to return the book. It may not be issued to you.\n";
    }
}

void Student::viewMyBooks() {
    Library::getInstance().listUserBooks(username);
}
