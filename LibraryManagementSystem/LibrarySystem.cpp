#include "LibrarySystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>

// Constructor - ensure safe initialization
LibrarySystem::LibrarySystem() : initialized(false) {
    // Initialize without requiring login
    initializeSystem();
}

// Ensure proper cleanup
LibrarySystem::~LibrarySystem() {
    saveBooks();
    saveUsers();
}

// Safe initialization method
void LibrarySystem::initializeSystem() {
    if (initialized) return;
    
    try {
        loadUsers();
        
        // If no users, create test users
        if (users.empty()) {
            users.push_back(std::make_shared<Student>("S001", "Alice Johnson", "student123"));
            users.push_back(std::make_shared<Student>("S002", "Bob Smith", "student456"));
            users.push_back(std::make_shared<Librarian>("L001", "Carol Williams", "librarian123"));
            users.push_back(std::make_shared<Librarian>("L002", "David Brown", "librarian456"));
            saveUsers();
        }
        
        loadBooks();
        
        // If no books, create test books
        if (books.empty()) {
            registerTestBooks();
        }
    } catch (const std::exception& e) {
        std::cerr << "Initialization error: " << e.what() << std::endl;
    }
    
    initialized = true;
}

// User authentication
bool LibrarySystem::login(const std::string& userID, const std::string& password) {
    for (const auto& user : users) {
        if (user->getUserID() == userID && user->authenticate(password)) {
            currentUser = user;
            return true;
        }
    }
    return false;
}

// User logout
void LibrarySystem::logout() {
    currentUser.reset();
}

// Get current user
std::shared_ptr<User> LibrarySystem::getCurrentUser() const {
    return currentUser;
}

// Load users from file
void LibrarySystem::loadUsers() {
    std::ifstream file(usersFile);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        auto parts = splitCSVLine(line);
        if (parts.size() < 4) continue;
        
        try {
            if (parts[3] == "student") {
                users.push_back(std::make_shared<Student>(parts[0], parts[1], parts[2]));
            } else if (parts[3] == "librarian") {
                users.push_back(std::make_shared<Librarian>(parts[0], parts[1], parts[2]));
            }
        } catch (...) {
            continue;
        }
    }
}

// Save users to file
void LibrarySystem::saveUsers() {
    std::ofstream file(usersFile);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open users file for writing." << std::endl;
        return;
    }

    for (const auto& user : users) {
        file << user->getUserID() << ","
             << user->getName() << ","
             << "password_placeholder" << ","  // In real app, store encrypted password
             << (user->isLibrarian() ? "librarian" : "student") << "\n";
    }
}

// Load books from file
void LibrarySystem::loadBooks() {
    std::ifstream file(booksFile);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        auto parts = splitCSVLine(line);
        if (parts.size() < 8) continue;

        // Process authors
        std::vector<std::string> authors;
        std::istringstream authorStream(parts[2]);
        std::string author;
        while (std::getline(authorStream, author, '|')) {
            if (!author.empty()) authors.push_back(author);
        }

        // Process subjects
        std::vector<std::string> subjects;
        std::istringstream subjectStream(parts[7]);
        std::string subject;
        while (std::getline(subjectStream, subject, '|')) {
            if (!subject.empty()) subjects.push_back(subject);
        }

        try {
            // Directly create book objects without login checks
            books.push_back(std::make_shared<Book>(
                parts[0], 
                parts[1], 
                authors, 
                std::stoi(parts[3]),
                parts[4], 
                std::stoi(parts[5]), 
                subjects
            ));
            books.back()->setAvailableCopies(std::stoi(parts[6]));
        } catch (...) {
            continue;
        }
    }
}

// Register test books directly without login check
void LibrarySystem::registerTestBooks() {
    // Directly create test books
    books.push_back(std::make_shared<Book>(
        "B001", 
        "Introduction to C++", 
        std::vector<std::string>{"Bjarne Stroustrup"}, 
        2013, 
        "Addison-Wesley", 
        5, 
        std::vector<std::string>{"Programming", "C++"}
    ));
    
    books.push_back(std::make_shared<Book>(
        "B002", 
        "Clean Code", 
        std::vector<std::string>{"Robert C. Martin"}, 
        2008, 
        "Prentice Hall", 
        3, 
        std::vector<std::string>{"Programming", "Software Engineering"}
    ));
    
    books.push_back(std::make_shared<Book>(
        "B003", 
        "Design Patterns", 
        std::vector<std::string>{"Erich Gamma", "Richard Helm", "Ralph Johnson", "John Vlissides"}, 
        1994, 
        "Addison-Wesley", 
        4, 
        std::vector<std::string>{"Programming", "Design Patterns"}
    ));
    
    saveBooks();
}

// Save books to file
void LibrarySystem::saveBooks() {
    std::ofstream file(booksFile);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open books file for writing." << std::endl;
        return;
    }

    for (const auto& book : books) {
        // Format authors
        std::ostringstream authorsStream;
        const auto& authors = book->getAuthors();
        for (size_t i = 0; i < authors.size(); ++i) {
            if (i != 0) authorsStream << "|";
            authorsStream << authors[i];
        }

        // Format subjects
        std::ostringstream subjectsStream;
        const auto& subjects = book->getSubjects();
        for (size_t i = 0; i < subjects.size(); ++i) {
            if (i != 0) subjectsStream << "|";
            subjectsStream << subjects[i];
        }

        file << book->getBookID() << ","
             << book->getTitle() << ","
             << authorsStream.str() << ","
             << book->getYear() << ","
             << book->getPublisher() << ","
             << book->getTotalCopies() << ","
             << book->getAvailableCopies() << ","
             << subjectsStream.str() << "\n";
    }
}

// Search books
std::vector<std::shared_ptr<Book>> LibrarySystem::searchBooks(const std::string& searchTerm) const {
    std::vector<std::shared_ptr<Book>> results;
    for (const auto& book : books) {
        if (book->matchesSearch(searchTerm)) {
            results.push_back(book);
        }
    }
    return results;
}

// Find book by ID
std::shared_ptr<Book> LibrarySystem::findBookByID(const std::string& bookID) const {
    for (const auto& book : books) {
        if (book->getBookID() == bookID) {
            return book;
        }
    }
    return nullptr;
}

// Borrow book
bool LibrarySystem::borrowBook(const std::string& bookID) {
    if (!currentUser) {
        std::cerr << "Error: User must be logged in to borrow books." << std::endl;
        return false;
    }
    
    auto book = findBookByID(bookID);
    if (!book || book->getAvailableCopies() <= 0) {
        return false;
    }

    book->decrementAvailableCopies();
    saveBooks();

    // Record borrowing
    std::ofstream file(borrowingsFile, std::ios::app);
    if (file.is_open()) {
        std::time_t now = std::time(nullptr);
        file << currentUser->getUserID() << "," << bookID << "," << now << "\n";
    }

    return true;
}

// Return book
bool LibrarySystem::returnBook(const std::string& bookID) {
    if (!currentUser) {
        std::cerr << "Error: User must be logged in to return books." << std::endl;
        return false;
    }
    
    auto book = findBookByID(bookID);
    if (!book) {
        return false;
    }

    book->incrementAvailableCopies();
    saveBooks();

    // Record return
    std::ofstream file(returnsFile, std::ios::app);
    if (file.is_open()) {
        std::time_t now = std::time(nullptr);
        file << currentUser->getUserID() << "," << bookID << "," << now << "\n";
    }

    return true;
}

// Calculate fine (simplified)
double LibrarySystem::calculateFine(const std::string& bookID) const {
    // Simplified implementation
    return 0.0;
}

// Register book (with login check)
void LibrarySystem::registerBook(
    const std::string& id, 
    const std::string& title, 
    const std::vector<std::string>& authors, 
    int year, 
    const std::string& publisher, 
    int totalCopies, 
    const std::vector<std::string>& subjects
) {
    if (!currentUser) {
        throw std::runtime_error("Error: User must be logged in to register books.");
    }
    
    if (!currentUser->isLibrarian()) {
        throw std::runtime_error("Error: Only librarians can register books.");
    }

    if (findBookByID(id)) {
        throw std::runtime_error("Book with this ID already exists");
    }

    books.push_back(std::make_shared<Book>(id, title, authors, year, publisher, totalCopies, subjects));
    saveBooks();
}

// CSV helpers
std::vector<std::string> LibrarySystem::splitCSVLine(const std::string& line) const {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(line);
    
    while (std::getline(tokenStream, token, ',')) {
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string LibrarySystem::joinCSV(const std::vector<std::string>& items) const {
    std::ostringstream oss;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i != 0) oss << ",";
        oss << items[i];
    }
    return oss.str();
}