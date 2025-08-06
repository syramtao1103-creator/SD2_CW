#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

class Book {
private:
    std::string bookID;
    std::string title;
    std::vector<std::string> authors;
    int year;
    std::string publisher;
    int totalCopies;
    int availableCopies;
    std::vector<std::string> subjects;

public:
    Book(const std::string& id, const std::string& t, const std::vector<std::string>& a, 
         int y, const std::string& p, int total, const std::vector<std::string>& sub);

    // Getters
    std::string getBookID() const;
    std::string getTitle() const;
    std::vector<std::string> getAuthors() const;
    int getYear() const;
    std::string getPublisher() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;
    std::vector<std::string> getSubjects() const;

    // Setters
    void setAvailableCopies(int count);
    void incrementAvailableCopies();
    void decrementAvailableCopies();

    // Utility
    std::string toString() const;
    bool matchesSearch(const std::string& searchTerm) const;
};

#endif // BOOK_H