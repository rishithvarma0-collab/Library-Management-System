// src/Library.cpp
#include "Library.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <filesystem>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

Library::Library() : dbFilePath(getDataFilePath()) {
    loadFromFile();
}

Library& Library::getInstance() {
    static Library instance;
    return instance;
}

std::string Library::getDataFilePath() {
    // Get executable path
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
    return (dataDir / "books.db").string();
}

void Library::loadFromFile() {
    // Ensure data directory exists
    std::filesystem::create_directories("data");
    std::ifstream fin(dbFilePath);
    if (!fin.is_open()) {
        std::cerr << "[Error] Could not open " << dbFilePath << " for reading.\n";
        return;
    }
    std::string line;
    books.clear();
    bookIndexMap.clear();

    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        Book book = Book::deserialize(line);
        bookIndexMap[book.getId()] = books.size();
        books.push_back(book);
    }
}

void Library::saveToFile() {
    // Ensure data directory exists
    std::filesystem::create_directories("data");
    std::ofstream fout(dbFilePath);
    if (!fout.is_open()) {
        std::cerr << "[Error] Could not open " << dbFilePath << " for writing.\n";
        return;
    }
    for (const auto& book : books) {
        fout << book.serialize() << "\n";
    }
}

// CRUD
bool Library::addBook(const Book& book) {
    if (bookExists(book.getId())) {
        return false;
    }
    books.push_back(book);
    bookIndexMap[book.getId()] = books.size() - 1;
    saveToFile();
    return true;
}

bool Library::removeBook(int id) {
    if (!bookExists(id)) {
        std::cout << "Book with ID " << id << " does not exist.\n";
        return false;
    }
    Book& book = books[bookIndexMap[id]];
    if (book.getStatus() == BookStatus::ISSUED) {
        std::cout << "Book is currently not in the library (issued to someone). Cannot remove.\n";
        return false;
    }
    size_t idx = bookIndexMap[id];
    books.erase(books.begin() + idx);
    bookIndexMap.clear();
    for (size_t i = 0; i < books.size(); ++i) {
        bookIndexMap[books[i].getId()] = i;
    }
    saveToFile();
    return true;
}

bool Library::bookExists(int id) const {
    return bookIndexMap.find(id) != bookIndexMap.end();
}

// Listing
void Library::listAllBooks() const {
    std::cout << "\n--- All Books ---\n";
    if (books.empty()) {
        std::cout << "No books in the library.\n";
        return;
    }
    for (const auto& book : books) {
        book.printDetails();
    }
}

void Library::searchBooks(const std::string& keyword) const {
    std::cout << "\n--- Search Results ---\n";
    for (const auto& book : books) {
        std::string title = book.getTitle();
        std::string author = book.getAuthor();
        if (title.find(keyword) != std::string::npos ||
            author.find(keyword) != std::string::npos) {
            book.printDetails();
        }
    }
}

// Issue / Return
bool Library::issueBook(int bookId, const std::string& toUser) {
    if (!bookExists(bookId)) return false;

    Book& book = books[bookIndexMap[bookId]];
    if (book.getStatus() == BookStatus::ISSUED) return false;

    book.issueTo(toUser);
    saveToFile();
    return true;
}

bool Library::returnBook(int bookId) {
    if (!bookExists(bookId)) return false;

    Book& book = books[bookIndexMap[bookId]];
    if (book.getStatus() == BookStatus::AVAILABLE) return false;

    book.returnBook();
    saveToFile();
    return true;
}

bool Library::returnBook(int bookId, const std::string& fromUser) {
    if (!bookExists(bookId)) return false;

    Book& book = books[bookIndexMap[bookId]];
    if (book.getIssuedTo() != fromUser) return false;

    book.returnBook();
    saveToFile();
    return true;
}

void Library::viewIssuedBooks() const {
    std::cout << "\n--- Issued Books ---\n";
    bool any = false;
    for (const auto& book : books) {
        if (book.getStatus() == BookStatus::ISSUED) {
            book.printDetails();
            any = true;
        }
    }
    if (!any) {
        std::cout << "No books are currently issued.\n";
    }
}

void Library::listUserBooks(const std::string& username) const {
    std::cout << "\n--- Books Issued to " << username << " ---\n";
    bool any = false;
    for (const auto& book : books) {
        if (book.getStatus() == BookStatus::ISSUED &&
            book.getIssuedTo() == username) {
            book.printDetails();
            any = true;
        }
    }
    if (!any) {
        std::cout << "No books issued to you.\n";
    }
}
