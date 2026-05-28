#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "Book.h"
#include "Library.h"

void resetTestLibrary() {
    std::ofstream clear(Library::getDataFilePath(), std::ios::trunc);
    clear.close();
    // Library::getInstance() = Library::getInstance();
}

TEST_CASE("Book Creation and Serialization", "[Book]") {
    Book b(1, "1984", "Orwell", "Penguin", 1949);
    REQUIRE(b.getId() == 1);
    REQUIRE(b.getTitle() == "1984");
    REQUIRE(b.getAuthor() == "Orwell");

    b.issueTo("alice");
    REQUIRE(b.getStatus() == BookStatus::ISSUED);
    REQUIRE(b.getIssuedTo() == "alice");

    b.returnBook();
    REQUIRE(b.getStatus() == BookStatus::AVAILABLE);
    REQUIRE(b.getIssuedTo().empty());

    auto s = b.serialize();
    auto b2 = Book::deserialize(s);
    REQUIRE(b2.getTitle() == b.getTitle());
}

TEST_CASE("Library Add Book", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    Book b1(10, "C++ Primer", "Lippman", "Pearson", 2012);
    REQUIRE(lib.addBook(b1) == true);
    // Duplicate add
    REQUIRE(lib.addBook(b1) == false);
}

TEST_CASE("Library Remove Book", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    Book b1(20, "Clean Code", "Martin", "Prentice", 2008);
    lib.addBook(b1);
    // Remove existing
    REQUIRE(lib.removeBook(20) == true);
    // Remove non-existent
    REQUIRE(lib.removeBook(999) == false);
}

TEST_CASE("Library Remove Issued Book", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    Book b1(30, "Effective STL", "Meyers", "O'Reilly", 2001);
    lib.addBook(b1);
    lib.issueBook(30, "bob");
    // Try to remove issued book
    REQUIRE(lib.removeBook(30) == false);
}

TEST_CASE("Library List All Books", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    // Should be empty
    std::ostringstream oss;
    std::streambuf* oldCout = std::cout.rdbuf(oss.rdbuf());
    lib.listAllBooks();
    std::cout.rdbuf(oldCout);
    REQUIRE(oss.str().find("No books in the library.") != std::string::npos);
    // Add and list
    lib.addBook(Book(40, "Intro to Algorithms", "CLRS", "MIT", 2009));
    oss.str("");
    std::cout.rdbuf(oss.rdbuf());
    lib.listAllBooks();
    std::cout.rdbuf(oldCout);
    REQUIRE(oss.str().find("Intro to Algorithms") != std::string::npos);
}

TEST_CASE("Library Issue and Return Book", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    Book b1(50, "Design Patterns", "GoF", "Addison", 1994);
    lib.addBook(b1);
    // Issue
    REQUIRE(lib.issueBook(50, "alice") == true);
    // Issue again (should fail)
    REQUIRE(lib.issueBook(50, "bob") == false);
    // Return
    REQUIRE(lib.returnBook(50) == true);
    // Return again (should fail)
    REQUIRE(lib.returnBook(50) == false);
}

TEST_CASE("Library Search Books", "[Library]") {
    resetTestLibrary();
    Library& lib = Library::getInstance();
    lib.addBook(Book(60, "Python Crash Course", "Matthes", "No Starch", 2015));
    lib.addBook(Book(61, "Automate the Boring Stuff", "Sweigart", "No Starch", 2015));
    std::ostringstream oss;
    std::streambuf* oldCout = std::cout.rdbuf(oss.rdbuf());
    lib.searchBooks("Python");
    std::cout.rdbuf(oldCout);
    REQUIRE(oss.str().find("Python Crash Course") != std::string::npos);
    REQUIRE(oss.str().find("Automate the Boring Stuff") == std::string::npos);
    // Search by author
    oss.str("");
    std::cout.rdbuf(oss.rdbuf());
    lib.searchBooks("Sweigart");
    std::cout.rdbuf(oldCout);
    REQUIRE(oss.str().find("Automate the Boring Stuff") != std::string::npos);
}
