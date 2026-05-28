// include/User.h
#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class User {
protected:
    std::string username;
    std::string password;
    std::string name;

public:
    User(const std::string& username, const std::string& password, const std::string& name);
    virtual ~User() = default;

    std::string getUsername() const;
    std::string getName() const;

    bool checkPassword(const std::string& input) const;

    // Pure virtual functions
    virtual void displayMenu() = 0;
    virtual std::string getRole() const = 0;

    // Serialization
    virtual std::string serialize() const = 0;
};

#endif // USER_H
