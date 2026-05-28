// include/Book.h
#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
#include <sstream>

enum class BookStatus {
    AVAILABLE,
    ISSUED
};

class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string publisher;
    int year;
    BookStatus status;
    std::string issuedTo; // username of the borrower (if issued)

public:
    // Constructors
    Book();
    Book(int id, const std::string& title, const std::string& author,
         const std::string& publisher, int year);

    // Getters
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    int getYear() const;
    BookStatus getStatus() const;
    std::string getIssuedTo() const;

    // Setters
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setPublisher(const std::string& publisher);
    void setYear(int year);
    void setStatus(BookStatus status);
    void setIssuedTo(const std::string& username);

    // Book operations
    void issueTo(const std::string& username);
    void returnBook();

    // Serialization
    std::string serialize() const;
    static Book deserialize(const std::string& line);

    // Display
    void printDetails() const;
};

#endif // BOOK_H
