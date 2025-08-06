#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include "Book.h"
#include "User.h"
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <ctime>

class LibrarySystem {
private:
    bool initialized = false;
    std::vector<std::shared_ptr<Book>> books;
    std::vector<std::shared_ptr<User>> users;
    std::shared_ptr<User> currentUser;
    
    // File paths
    const std::string booksFile = "books.csv";
    const std::string usersFile = "users.csv";
    const std::string borrowingsFile = "borrowings.csv";
    const std::string returnsFile = "returns.csv";
    const std::string finesFile = "fines.csv";
    
    // Safe initialization
    void initializeSystem();
    
    // Helper methods
    void registerTestBooks();
    void loadUsers();
    void saveUsers();
    void loadBooks();
    void saveBooks();
    
    // CSV helpers
    std::vector<std::string> splitCSVLine(const std::string& line) const;
    std::string joinCSV(const std::vector<std::string>& items) const;

public:
    LibrarySystem();
    ~LibrarySystem();

    // User management
    bool login(const std::string& userID, const std::string& password);
    void logout();
    std::shared_ptr<User> getCurrentUser() const;

    // Book management
    void registerBook(
        const std::string& id, 
        const std::string& title, 
        const std::vector<std::string>& authors, 
        int year, 
        const std::string& publisher, 
        int totalCopies, 
        const std::vector<std::string>& subjects
    );
    
    std::vector<std::shared_ptr<Book>> searchBooks(const std::string& searchTerm) const;
    std::shared_ptr<Book> findBookByID(const std::string& bookID) const;

    // Borrowing operations
    bool borrowBook(const std::string& bookID);
    bool returnBook(const std::string& bookID);
    double calculateFine(const std::string& bookID) const;
};

#endif // LIBRARYSYSTEM_H