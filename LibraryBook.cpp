#include "LibraryBook.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Default Constructor
LibraryBook::LibraryBook() {
    bookID = 0;
    title = "";
    author = "";
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed = false;
}

// Parameterized Constructor
LibraryBook::LibraryBook(int id, string t, string a) {
    bookID = id;
    title = t;
    author = a;
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed = false;
}

// Destructor
LibraryBook::~LibraryBook() {
    cout << "[Book \"" << title << "\" removed from system]\n";
}

// Getters
int LibraryBook::getBookID() const { return bookID; }
string LibraryBook::getTitle() const { return title; }
string LibraryBook::getAuthor() const { return author; }
string LibraryBook::getBorrowerName() const { return borrowerName; }
int LibraryBook::getDaysBorrowed() const { return daysBorrowed; }
bool LibraryBook::getBorrowStatus() const { return isBorrowed; }

// Setters
void LibraryBook::setBookID(int id) { bookID = id; }
void LibraryBook::setTitle(string t) { title = t; }
void LibraryBook::setAuthor(string a) { author = a; }
void LibraryBook::setBorrowerName(string name) { borrowerName = name; }
void LibraryBook::setDaysBorrowed(int days) { daysBorrowed = days; }
void LibraryBook::setBorrowStatus(bool status) { isBorrowed = status; }

// Display book details
void LibraryBook::displayBook() const {
    cout << "------------------------------\n";
    cout << "ID     : " << bookID << "\n";
    cout << "Title  : " << title << "\n";
    cout << "Author : " << author << "\n";
    cout << "Status : " << (isBorrowed ? "Borrowed" : "Available") << "\n";
    if (isBorrowed) {
        cout << "Borrower: " << borrowerName << "\n";
        cout << "Days    : " << daysBorrowed << "\n";
        if (isOverdue())
            cout << "Fine    : $" << fixed << setprecision(2) << calculateFine() << "\n";
    }
}

// Max allowed days = 14
bool LibraryBook::isOverdue() const {
    return isBorrowed && daysBorrowed > 14;
}

// Fine: $0.50 per extra day
double LibraryBook::calculateFine() const {
    if (!isOverdue()) return 0.0;
    return (daysBorrowed - 14) * 0.50;
}
