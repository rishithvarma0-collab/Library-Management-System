// include/Admin.h
#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "Library.h"

class Admin : public User {
public:
    Admin(const std::string& username, const std::string& password, const std::string& name);

    // Admin-specific functions
    void displayMenu() override;
    std::string getRole() const override;

    std::string serialize() const override;

private:
    void addBook();
    void removeBook();
    void listAllBooks();
    void issueBook();
    void returnBook();
    void viewIssuedBooks();
};

#endif // ADMIN_H
