#include "User.h"

User::User(const std::string& id, const std::string& n, const std::string& p)
    : userID(id), name(n), password(p) {}

std::string User::getUserID() const { return userID; }
std::string User::getName() const { return name; }

bool User::authenticate(const std::string& p) const {
    return password == p;
}

// Student implementation
Student::Student(const std::string& id, const std::string& n, const std::string& p)
    : User(id, n, p) {}

bool Student::isLibrarian() const { return false; }
std::string Student::getRole() const { return "Student"; }

// Librarian implementation
Librarian::Librarian(const std::string& id, const std::string& n, const std::string& p)
    : User(id, n, p) {}

bool Librarian::isLibrarian() const { return true; }
std::string Librarian::getRole() const { return "Librarian"; }