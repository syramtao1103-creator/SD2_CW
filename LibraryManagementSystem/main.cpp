#include "LibrarySystem.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

void clearInputBuffer();
void displayMenu(const shared_ptr<User>& user);
void librarianMenu(LibrarySystem& system);
void studentMenu(LibrarySystem& system);

int main() {
    // Initialize the system
    LibrarySystem system;
    
    cout << "====================================" << endl;
    cout << "|    Welcome to Library System    |" << endl;
    cout << "====================================" << endl;
    
    while (true) {
        cout << "\n=== Account Type Selection ===" << endl;
        cout << "1. Librarian Login" << endl;
        cout << "2. Student Login" << endl;
        cout << "0. Exit System" << endl;
        cout << "Select option: ";

        int choice;
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            clearInputBuffer();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        clearInputBuffer();

        string userID, password;

        switch (choice) {
            case 1: { // Librarian Login
                cout << "\n=== Librarian Login ===" << endl;
                cout << "User ID: ";
                getline(cin, userID);
                cout << "Password: ";
                getline(cin, password);

                if (system.login(userID, password) && system.getCurrentUser()->isLibrarian()) {
                    auto user = system.getCurrentUser();
                    cout << "\nWelcome Librarian, " << user->getName() << endl;
                    librarianMenu(system);
                } else {
                    cout << "Invalid librarian credentials, please try again." << endl;
                }
                break;
            }
            case 2: { // Student Login
                cout << "\n=== Student Login ===" << endl;
                cout << "User ID: ";
                getline(cin, userID);
                cout << "Password: ";
                getline(cin, password);

                if (system.login(userID, password) && !system.getCurrentUser()->isLibrarian()) {
                    auto user = system.getCurrentUser();
                    cout << "\nWelcome, " << user->getName() << endl;
                    studentMenu(system);
                } else {
                    cout << "Invalid student credentials, please try again." << endl;
                }
                break;
            }
            case 0: // Exit System
                cout << "Exiting system. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid selection, please try again." << endl;
        }
    }
    
    return 0;
}

// Clear the input buffer
void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Display menu based on user role
void displayMenu(const shared_ptr<User>& user) {
    cout << "\n=== Main Menu ===" << endl;
    cout << "1. Search Books" << endl;
    cout << "2. Borrow Book" << endl;
    cout << "3. Return Book" << endl;
    cout << "4. Check Fines" << endl;
    
    if (user->isLibrarian()) {
        cout << "5. Register New Book" << endl;
        cout << "6. View All Books" << endl;
    }
    
    cout << "0. Logout" << endl;
    cout << "Enter your choice: ";
}

// Student menu functions
void studentMenu(LibrarySystem& system) {
    auto user = system.getCurrentUser();
    bool continueSession = true;
    
    while (continueSession) {
        displayMenu(user);
        
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            clearInputBuffer();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: { // Search books
                cout << "Enter search term (Book ID or Title): ";
                string searchTerm;
                getline(cin, searchTerm);
                
                auto results = system.searchBooks(searchTerm);
                if (results.empty()) {
                    cout << "No books found matching your search." << endl;
                } else {
                    cout << "\nSearch Results:" << endl;
                    for (const auto& book : results) {
                        cout << book->toString() << endl;
                    }
                }
                break;
            }
            case 2: { // Borrow book
                cout << "Enter Book ID to borrow: ";
                string bookID;
                getline(cin, bookID);
                
                if (system.borrowBook(bookID)) {
                    cout << "Book borrowed successfully." << endl;
                } else {
                    cout << "Failed to borrow book. It may be unavailable." << endl;
                }
                break;
            }
            case 3: { // Return book
                cout << "Enter Book ID to return: ";
                string bookID;
                getline(cin, bookID);
                
                if (system.returnBook(bookID)) {
                    cout << "Book returned successfully." << endl;
                    
                    double fine = system.calculateFine(bookID);
                    if (fine > 0) {
                        cout << "Fine incurred: $" << fixed << setprecision(2) << fine << endl;
                    }
                } else {
                    cout << "Return failed. You may not have borrowed this book." << endl;
                }
                break;
            }
            case 4: { // Check fines
                cout << "Enter Book ID to check fines: ";
                string bookID;
                getline(cin, bookID);
                
                double fine = system.calculateFine(bookID);
                if (fine > 0) {
                    cout << "Fine for this book: $" << fixed << setprecision(2) << fine << endl;
                } else {
                    cout << "No fines for this book." << endl;
                }
                break;
            }
            case 0: // Logout
                system.logout();
                cout << "Logged out successfully. Returning to login menu." << endl;
                continueSession = false;
                break;
            default:
                cout << "Invalid selection, please try again." << endl;
        }
    }
}

// Librarian menu functions
void librarianMenu(LibrarySystem& system) {
    auto user = system.getCurrentUser();
    bool continueSession = true;
    
    while (continueSession) {
        displayMenu(user);
        
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            clearInputBuffer();
            cout << "Invalid input, please enter a number." << endl;
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: { // Search books
                cout << "Enter search term (Book ID or Title): ";
                string searchTerm;
                getline(cin, searchTerm);
                
                auto results = system.searchBooks(searchTerm);
                if (results.empty()) {
                    cout << "No books found matching your search." << endl;
                } else {
                    cout << "\nSearch Results:" << endl;
                    for (const auto& book : results) {
                        cout << book->toString() << endl;
                    }
                }
                break;
            }
            case 2: { // Borrow book
                cout << "Enter Book ID to borrow: ";
                string bookID;
                getline(cin, bookID);
                
                if (system.borrowBook(bookID)) {
                    cout << "Book borrowed successfully." << endl;
                } else {
                    cout << "Failed to borrow book. It may be unavailable." << endl;
                }
                break;
            }
            case 3: { // Return book
                cout << "Enter Book ID to return: ";
                string bookID;
                getline(cin, bookID);
                
                if (system.returnBook(bookID)) {
                    cout << "Book returned successfully." << endl;
                    
                    double fine = system.calculateFine(bookID);
                    if (fine > 0) {
                        cout << "Fine incurred: $" << fixed << setprecision(2) << fine << endl;
                    }
                } else {
                    cout << "Return failed. You may not have borrowed this book." << endl;
                }
                break;
            }
            case 4: { // Check fines
                cout << "Enter Book ID to check fines: ";
                string bookID;
                getline(cin, bookID);
                
                double fine = system.calculateFine(bookID);
                if (fine > 0) {
                    cout << "Fine for this book: $" << fixed << setprecision(2) << fine << endl;
                } else {
                    cout << "No fines for this book." << endl;
                }
                break;
            }
            case 5: { // Register new book
                try {
                    string id, title, publisher;
                    vector<string> authors, subjects;
                    int year, totalCopies;
                    
                    cout << "Enter Book ID: ";
                    getline(cin, id);
                    
                    cout << "Enter Title: ";
                    getline(cin, title);
                    
                    cout << "Enter Authors (comma separated): ";
                    string authorsInput;
                    getline(cin, authorsInput);
                    istringstream authorStream(authorsInput);
                    string author;
                    while (getline(authorStream, author, ',')) {
                        authors.push_back(author);
                    }
                    
                    cout << "Enter Publication Year: ";
                    cin >> year;
                    clearInputBuffer();
                    
                    cout << "Enter Publisher: ";
                    getline(cin, publisher);
                    
                    cout << "Enter Total Copies: ";
                    cin >> totalCopies;
                    clearInputBuffer();
                    
                    cout << "Enter Subjects (comma separated): ";
                    string subjectsInput;
                    getline(cin, subjectsInput);
                    istringstream subjectStream(subjectsInput);
                    string subject;
                    while (getline(subjectStream, subject, ',')) {
                        subjects.push_back(subject);
                    }
                    
                    system.registerBook(id, title, authors, year, publisher, totalCopies, subjects);
                    cout << "Book registered successfully." << endl;
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            case 6: { // View all books
                auto books = system.searchBooks("");
                if (books.empty()) {
                    cout << "No books in the library." << endl;
                } else {
                    cout << "\nAll Books in Library:" << endl;
                    for (const auto& book : books) {
                        cout << book->toString() << endl;
                    }
                }
                break;
            }
            case 0: // Logout
                system.logout();
                cout << "Logged out successfully. Returning to login menu." << endl;
                continueSession = false;
                break;
            default:
                cout << "Invalid selection, please try again." << endl;
        }
    }
}