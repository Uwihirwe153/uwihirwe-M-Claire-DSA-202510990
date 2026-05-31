#include <iostream>
#include "LibraryBook.h"
#include "Functions.h"
using namespace std;

int main() {
    LibraryBook books[MAX_BOOKS];
    int count  = 0;
    int choice = 0;

    cout << "=========================================\n";
    cout << "   LIBRARY BOOK BORROWING SYSTEM\n";
    cout << "   Kigali Independent University\n";
    cout << "=========================================\n";

    do {
        cout << "\n------------- MAIN MENU -------------\n";
        cout << " 1. Add New Book\n";
        cout << " 2. Display All Books\n";
        cout << " 3. Borrow Book\n";
        cout << " 4. Return Book\n";
        cout << " 5. Search Book by ID\n";
        cout << " 6. Display Overdue Books\n";
        cout << " 7. Calculate Total Fines\n";
        cout << " 8. Exit\n";
        cout << "-------------------------------------\n";
        cout << "Enter your choice: ";
        cin  >> choice;

        switch (choice) {
            case 1: addBook(books, count);            break;
            case 2: displayBooks(books, count);       break;
            case 3: borrowBookMenu(books, count);     break;
            case 4: returnBookMenu(books, count);     break;
            case 5: searchBook(books, count);         break;
            case 6: displayOverdueBooks(books, count);break;
            case 7: calculateTotalFines(books, count);break;
            case 8:
                cout << "\nExiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please enter 1-8.\n";
        }

    } while (choice != 8);

    // Destructors will fire here for all book objects in the array
    return 0;
}
