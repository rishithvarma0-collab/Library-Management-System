// include/Library.h
#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <vector>
#include <unordered_map>
#include <string>
#include <filesystem>

class Library {
private:
    std::vector<Book> books;
    std::unordered_map<int, size_t> bookIndexMap; // Book ID -> index in books

    std::string dbFilePath;

    Library();  // Private constructor for Singleton

    void loadFromFile();
    void saveToFile();

public:
    // Disable copy/move
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    static Library& getInstance();
    static std::string getDataFilePath();

    // Book Operations
    bool addBook(const Book& book);
    bool removeBook(int id);
    void listAllBooks() const;
    void searchBooks(const std::string& keyword) const;

    bool issueBook(int bookId, const std::string& toUser);
    bool returnBook(int bookId);
    bool returnBook(int bookId, const std::string& fromUser);
    void viewIssuedBooks() const;
    void listUserBooks(const std::string& username) const;

    // Extra utility
    bool bookExists(int id) const;
};

#endif // LIBRARY_H
