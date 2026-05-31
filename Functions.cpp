#include "Functions.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ── Print a decorative separator line ───────────────────────────────────────
void printSeparator() {
    cout << string(85, '-') << "\n";
}

// ── Print the column header for book listings ────────────────────────────────
void printHeader() {
    printSeparator();
    cout << left
         << setw(6)  << "ID"
         << setw(28) << "Title"
         << setw(22) << "Author"
         << setw(7)  << "Borrowed"
         << setw(18) << "Borrower"
         << "Days\n";
    printSeparator();
}

// ── 1. Add New Book ──────────────────────────────────────────────────────────
void addBook(LibraryBook books[], int &count) {
    if (count >= MAX_BOOKS) {
        cout << "Library is full. Cannot add more books.\n";
        return;
    }

    int    id;
    string title, author;

    cout << "\n=== ADD NEW BOOK ===\n";
    cout << "Enter Book ID   : "; cin >> id;
    cin.ignore();

    // Check for duplicate ID
    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            cout << "A book with ID " << id << " already exists.\n";
            return;
        }
    }

    cout << "Enter Title     : "; getline(cin, title);
    cout << "Enter Author    : "; getline(cin, author);

    books[count] = LibraryBook(id, title, author);
    count++;
    cout << "Book added successfully!\n";
}

// ── 2. Display All Books ─────────────────────────────────────────────────────
void displayBooks(LibraryBook books[], int count) {
    cout << "\n=== ALL BOOKS (" << count << " total) ===\n";
    if (count == 0) { cout << "No books in the library.\n"; return; }

    printHeader();
    for (int i = 0; i < count; i++)
        books[i].displayBook();
    printSeparator();
}

// ── 3. Borrow Book ───────────────────────────────────────────────────────────
void borrowBookMenu(LibraryBook books[], int count) {
    if (count == 0) { cout << "No books available.\n"; return; }

    int    id, days;
    string borrower;

    cout << "\n=== BORROW BOOK ===\n";
    cout << "Enter Book ID to borrow : "; cin >> id;
    cin.ignore();

    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            if (books[i].getBorrowStatus()) {
                cout << "Book is already borrowed by "
                     << books[i].getBorrowerName() << ".\n";
                return;
            }
            cout << "Enter your name         : "; getline(cin, borrower);
            cout << "Enter number of days    : "; cin >> days;
            if (days <= 0) { cout << "Invalid number of days.\n"; return; }
            books[i].borrowBook(borrower, days);
            cout << "Book \"" << books[i].getTitle()
                 << "\" borrowed successfully by " << borrower << ".\n";
            if (books[i].isOverdue())
                cout << "Note: This book is already overdue. Fine: "
                     << books[i].calculateFine() << " RWF.\n";
            return;
        }
    }
    cout << "Book with ID " << id << " not found.\n";
}

// ── 4. Return Book ───────────────────────────────────────────────────────────
void returnBookMenu(LibraryBook books[], int count) {
    if (count == 0) { cout << "No books in the library.\n"; return; }

    int id;
    cout << "\n=== RETURN BOOK ===\n";
    cout << "Enter Book ID to return : "; cin >> id;

    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            if (!books[i].getBorrowStatus()) {
                cout << "This book is not currently borrowed.\n";
                return;
            }
            double fine = books[i].calculateFine();
            cout << "Returning \"" << books[i].getTitle() << "\"";
            if (fine > 0)
                cout << " — Outstanding fine: " << fine << " RWF";
            cout << ".\n";
            books[i].returnBook();
            cout << "Book returned successfully!\n";
            return;
        }
    }
    cout << "Book with ID " << id << " not found.\n";
}

// ── 5. Search Book by ID ─────────────────────────────────────────────────────
void searchBook(LibraryBook books[], int count) {
    int id;
    cout << "\n=== SEARCH BOOK ===\n";
    cout << "Enter Book ID to search : "; cin >> id;

    for (int i = 0; i < count; i++) {
        if (books[i].getBookID() == id) {
            cout << "\nBook found:\n";
            printHeader();
            books[i].displayBook();
            printSeparator();
            return;
        }
    }
    cout << "No book found with ID " << id << ".\n";
}

// ── 6. Display Overdue Books ─────────────────────────────────────────────────
void displayOverdueBooks(LibraryBook books[], int count) {
    cout << "\n=== OVERDUE BOOKS (borrowed > 14 days) ===\n";

    int found = 0;
    printHeader();
    for (int i = 0; i < count; i++) {
        if (books[i].isOverdue()) {
            books[i].displayBook();
            found++;
        }
    }
    printSeparator();

    if (found == 0)
        cout << "No overdue books at the moment.\n";
    else
        cout << found << " overdue book(s) found.\n";
}

// ── 7. Calculate Total Fines ─────────────────────────────────────────────────
void calculateTotalFines(LibraryBook books[], int count) {
    cout << "\n=== TOTAL FINES SUMMARY ===\n";
    double total = 0.0;
    bool   any   = false;

    printSeparator();
    cout << left << setw(6) << "ID"
         << setw(28) << "Title"
         << setw(20) << "Borrower"
         << setw(8)  << "Days"
         << "Fine (RWF)\n";
    printSeparator();

    for (int i = 0; i < count; i++) {
        if (books[i].isOverdue()) {
            double fine = books[i].calculateFine();
            total += fine;
            any = true;
            cout << left
                 << setw(6)  << books[i].getBookID()
                 << setw(28) << books[i].getTitle()
                 << setw(20) << books[i].getBorrowerName()
                 << setw(8)  << books[i].getDaysBorrowed()
                 << fixed << setprecision(2) << fine << "\n";
        }
    }

    printSeparator();
    if (!any)
        cout << "No fines to report.\n";
    else
        cout << right << setw(60) << "TOTAL FINES: "
             << fixed << setprecision(2) << total << " RWF\n";
}
