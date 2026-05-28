// src/User.cpp
#include "User.h"

User::User(const std::string& uname, const std::string& pwd, const std::string& nm)
    : username(uname), password(pwd), name(nm) {}

std::string User::getUsername() const {
    return username;
}

std::string User::getName() const {
    return name;
}

bool User::checkPassword(const std::string& input) const {
    return password == input;
}
