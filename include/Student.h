// include/Student.h
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include "Library.h"

class Student : public User {
public:
    Student(const std::string& username, const std::string& password, const std::string& name);

    void displayMenu() override;
    std::string getRole() const override;

    std::string serialize() const override;

private:
    void searchBook();
    void borrowBook();
    void returnBook();
    void viewMyBooks();
};

#endif // STUDENT_H
