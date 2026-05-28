// src/Book.cpp
#include "Book.h"

Book::Book() : id(0), year(0), status(BookStatus::AVAILABLE), issuedTo("") {}

Book::Book(int id, const std::string& title, const std::string& author,
           const std::string& publisher, int year)
    : id(id), title(title), author(author), publisher(publisher),
      year(year), status(BookStatus::AVAILABLE), issuedTo("") {}

// Getters
int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getPublisher() const { return publisher; }
int Book::getYear() const { return year; }
BookStatus Book::getStatus() const { return status; }
std::string Book::getIssuedTo() const { return issuedTo; }

// Setters
void Book::setTitle(const std::string& t) { title = t; }
void Book::setAuthor(const std::string& a) { author = a; }
void Book::setPublisher(const std::string& p) { publisher = p; }
void Book::setYear(int y) { year = y; }
void Book::setStatus(BookStatus s) { status = s; }
void Book::setIssuedTo(const std::string& u) { issuedTo = u; }

// Operations
void Book::issueTo(const std::string& username) {
    status = BookStatus::ISSUED;
    issuedTo = username;
}

void Book::returnBook() {
    status = BookStatus::AVAILABLE;
    issuedTo = "";
}

// Serialization format: ID|Title|Author|Publisher|Year|Status|IssuedTo
std::string Book::serialize() const {
    std::stringstream ss;
    ss << id << "|" << title << "|" << author << "|" << publisher << "|"
       << year << "|" << (status == BookStatus::AVAILABLE ? "A" : "I") << "|"
       << issuedTo;
    return ss.str();
}

Book Book::deserialize(const std::string& line) {
    std::stringstream ss(line);
    std::string token;
    int id, year;
    std::string title, author, publisher, statusStr, issuedTo;

    std::getline(ss, token, '|');
    id = std::stoi(token);
    std::getline(ss, title, '|');
    std::getline(ss, author, '|');
    std::getline(ss, publisher, '|');
    std::getline(ss, token, '|');
    year = std::stoi(token);
    std::getline(ss, statusStr, '|');
    std::getline(ss, issuedTo, '|');

    Book book(id, title, author, publisher, year);
    book.setStatus(statusStr == "A" ? BookStatus::AVAILABLE : BookStatus::ISSUED);
    book.setIssuedTo(issuedTo);
    return book;
}

// Display
void Book::printDetails() const {
    std::cout << "Book ID: " << id << "\n"
              << "Title  : " << title << "\n"
              << "Author : " << author << "\n"
              << "Publisher: " << publisher << "\n"
              << "Year   : " << year << "\n"
              << "Status : " << (status == BookStatus::AVAILABLE ? "Available" : "Issued to " + issuedTo)
              << "\n-----------------------------------\n";
}
