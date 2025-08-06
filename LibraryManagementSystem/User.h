#ifndef USER_H
#define USER_H

#include <string>
#include <memory>

class User {
protected:
    std::string userID;
    std::string name;
    std::string password;

public:
    User(const std::string& id, const std::string& n, const std::string& p);
    virtual ~User() = default;

    // Getters
    std::string getUserID() const;
    std::string getName() const;
    
    // Authentication
    bool authenticate(const std::string& p) const;

    // Role identification
    virtual bool isLibrarian() const = 0;
    virtual std::string getRole() const = 0;
};

class Student : public User {
public:
    Student(const std::string& id, const std::string& n, const std::string& p);
    
    // Implement pure virtual functions
    bool isLibrarian() const override;
    std::string getRole() const override;
};

class Librarian : public User {
public:
    Librarian(const std::string& id, const std::string& n, const std::string& p);
    
    // Implement pure virtual functions
    bool isLibrarian() const override;
    std::string getRole() const override;
};

#endif // USER_H