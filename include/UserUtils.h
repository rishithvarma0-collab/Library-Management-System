#ifndef USERUTILS_H
#define USERUTILS_H

#include <string>
#include <vector>
#include <memory>
#include "User.h"

std::string getUserDBPath();
std::vector<std::shared_ptr<User>> loadUsers(const std::string& filename);

#endif // USERUTILS_H 