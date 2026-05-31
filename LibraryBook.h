#ifndef LIBRARYBOOK_H
#define LIBRARYBOOK_H

#include <string>
using namespace std;

class LibraryBook {
private:
    int bookID;
    string title;
    string author;
    string borrowerName;
    int daysBorrowed;
    bool isBorrowed;

public:
    // Constructors & Destructor
    LibraryBook();
    LibraryBook(int id, string title, string author);
    ~LibraryBook();

    // Getters
    int getBookID() const;
    string getTitle() const;
    string getAuthor() const;
    string getBorrowerName() const;
    int getDaysBorrowed() const;
    bool getBorrowStatus() const;

    // Setters
    void setBookID(int id);
    void setTitle(string t);
    void setAuthor(string a);
    void setBorrowerName(string name);
    void setDaysBorrowed(int days);
    void setBorrowStatus(bool status);

    // Functional Methods
    void displayBook() const;
    bool isOverdue() const;
    double calculateFine() const;
    void borrowBook(string borrower, int days);
    void returnBook();
};

#endif
