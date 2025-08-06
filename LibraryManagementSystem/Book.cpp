#include "Book.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

Book::Book(const std::string& id, const std::string& t, const std::vector<std::string>& a, 
           int y, const std::string& p, int total, const std::vector<std::string>& sub)
    : bookID(id), title(t), authors(a), year(y), publisher(p), 
      totalCopies(total), availableCopies(total), subjects(sub) {}

std::string Book::getBookID() const { return bookID; }
std::string Book::getTitle() const { return title; }
std::vector<std::string> Book::getAuthors() const { return authors; }
int Book::getYear() const { return year; }
std::string Book::getPublisher() const { return publisher; }
int Book::getTotalCopies() const { return totalCopies; }
int Book::getAvailableCopies() const { return availableCopies; }
std::vector<std::string> Book::getSubjects() const { return subjects; }

void Book::setAvailableCopies(int count) { availableCopies = count; }
void Book::incrementAvailableCopies() { availableCopies++; }
void Book::decrementAvailableCopies() { availableCopies--; }

std::string Book::toString() const {
    std::ostringstream oss;
    oss << "Book ID: " << bookID << "\n"
        << "Title: " << title << "\n"
        << "Authors: ";
    for (size_t i = 0; i < authors.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << authors[i];
    }
    oss << "\nYear: " << year << "\n"
        << "Publisher: " << publisher << "\n"
        << "Total Copies: " << totalCopies << "\n"
        << "Available Copies: " << availableCopies << "\n"
        << "Subjects: ";
    for (size_t i = 0; i < subjects.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << subjects[i];
    }
    return oss.str();
}

bool Book::matchesSearch(const std::string& searchTerm) const {
    // 转换为小写以进行不区分大小写的搜索
    std::string lowerSearch = searchTerm;
    std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
    
    // 检查书ID
    if (bookID == searchTerm) return true;
    
    // 检查标题（不区分大小写）
    std::string lowerTitle = title;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    if (lowerTitle.find(lowerSearch) != std::string::npos) return true;
    
    return false;
}