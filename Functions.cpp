#include "Functions.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Add a new book
void addBook(LibraryBook books[], int &count) {
    if (count >= 100) {
        cout << "Library is full!\n";
        return;
    }
    int id;
    string title, author;
    cout << "Enter Book ID   : "; cin >> id;
    cin.ignore();
    cout << "Enter Title     : "; getline(cin, title);
    cout << "Enter Author    : "; getline(cin, author);

    books[count] = LibraryBook(id, title, author);
    count++;
    cout << "Book added successfully!\n";
}

// Display all books
void displayBooks(LibraryBook books[], int count) {
    if (count == 0) { cout << "No books in system.\n"; return; }
    cout << "\n===== ALL BOOKS =====\n";
    for (int i = 0; i < count; i++)
        books[i].displayBook();
}

// Search book by ID
void searchBook(LibraryBook books[], int count) {
    int id;
    cout << "Enter Book ID to search: "; cin >> id;
    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            cout << "\nBook Found:\n";
            books[i].displayBook();
            return;
        }
    }
    cout << "Book with ID " << id << " not found.\n";
}

// Borrow a book
void borrowBookMenu(LibraryBook books[], int count) {
    int id, days;
    string borrower;
    cout << "Enter Book ID to borrow: "; cin >> id;
    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            if (books[i].getBorrowStatus()) {
                cout << "Book is already borrowed.\n";
                return;
            }
            cin.ignore();
            cout << "Enter Borrower Name   : "; getline(cin, borrower);
            cout << "Enter Days to Borrow  : "; cin >> days;
            books[i].setBorrowerName(borrower);
            books[i].setDaysBorrowed(days);
            books[i].setBorrowStatus(true);
            cout << "Book borrowed successfully!\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

// Return a book
void returnBookMenu(LibraryBook books[], int count) {
    int id;
    cout << "Enter Book ID to return: "; cin >> id;
    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            if (!books[i].getBorrowStatus()) {
                cout << "This book was not borrowed.\n";
                return;
            }
            if (books[i].isOverdue())
                cout << "Overdue fine: $" << fixed << setprecision(2) << books[i].calculateFine() << "\n";
            books[i].setBorrowerName("");
            books[i].setDaysBorrowed(0);
            books[i].setBorrowStatus(false);
            cout << "Book returned successfully!\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

// Display overdue books
void displayOverdueBooks(LibraryBook books[], int count) {
    bool found = false;
    cout << "\n===== OVERDUE BOOKS =====\n";
    for (int i = 0; i < count; i++) {
        if (books[i].isOverdue()) {
            books[i].displayBook();
            found = true;
        }
    }
    if (!found) cout << "No overdue books.\n";
}

// Calculate total fines
void calculateTotalFines(LibraryBook books[], int count) {
    double total = 0;
    for (int i = 0; i < count; i++)
        total += books[i].calculateFine();
    cout << fixed << setprecision(2);
    cout << "\nTotal Fines Owed: $" << total << "\n";
}
