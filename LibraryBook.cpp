#include "LibraryBook.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ── Default Constructor ──────────────────────────────────────────────────────
LibraryBook::LibraryBook() {
    bookID       = 0;
    title        = "Unknown";
    author       = "Unknown";
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed   = false;
}

// ── Parameterized Constructor ────────────────────────────────────────────────
LibraryBook::LibraryBook(int id, string t, string a) {
    bookID       = id;
    title        = t;
    author       = a;
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed   = false;
}

// ── Destructor ───────────────────────────────────────────────────────────────
LibraryBook::~LibraryBook() {
    cout << "[Destructor called] Book object \"" << title << "\" has been destroyed.\n";
}

// ── Getters ──────────────────────────────────────────────────────────────────
int    LibraryBook::getBookID()       const { return bookID; }
string LibraryBook::getTitle()        const { return title; }
string LibraryBook::getAuthor()       const { return author; }
string LibraryBook::getBorrowerName() const { return borrowerName; }
int    LibraryBook::getDaysBorrowed() const { return daysBorrowed; }
bool   LibraryBook::getBorrowStatus() const { return isBorrowed; }

// ── Setters ──────────────────────────────────────────────────────────────────
void LibraryBook::setBookID(int id)        { bookID = id; }
void LibraryBook::setTitle(string t)       { title = t; }
void LibraryBook::setAuthor(string a)      { author = a; }
void LibraryBook::setBorrowerName(string n){ borrowerName = n; }
void LibraryBook::setDaysBorrowed(int d)   { daysBorrowed = d; }
void LibraryBook::setBorrowStatus(bool s)  { isBorrowed = s; }

// ── Display a single book ────────────────────────────────────────────────────
void LibraryBook::displayBook() const {
    cout << left
         << setw(6)  << bookID
         << setw(28) << title
         << setw(22) << author
         << setw(7)  << (isBorrowed ? "Yes" : "No");

    if (isBorrowed) {
        cout << setw(18) << borrowerName
             << setw(5)  << daysBorrowed << " days";
        if (isOverdue())
            cout << "  *** OVERDUE (Fine: " << fixed << setprecision(2)
                 << calculateFine() << " RWF) ***";
    }
    cout << "\n";
}

// ── Overdue logic: more than 14 days = overdue ───────────────────────────────
bool LibraryBook::isOverdue() const {
    return isBorrowed && daysBorrowed > 14;
}

// ── Fine: 50 RWF per extra day beyond the 14-day limit ──────────────────────
double LibraryBook::calculateFine() const {
    if (!isOverdue()) return 0.0;
    return (daysBorrowed - 14) * 50.0;
}

// ── Borrow a book ────────────────────────────────────────────────────────────
void LibraryBook::borrowBook(string borrower, int days) {
    isBorrowed   = true;
    borrowerName = borrower;
    daysBorrowed = days;
}

// ── Return a book ────────────────────────────────────────────────────────────
void LibraryBook::returnBook() {
    isBorrowed   = false;
    borrowerName = "";
    daysBorrowed = 0;
}
