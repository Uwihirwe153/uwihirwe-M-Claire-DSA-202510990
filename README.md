# Library Book Borrowing System

A C++ console application for managing library books using Object-Oriented Programming.

## Features
- Add, display, search books
- Borrow and return books
- Detect overdue books (limit: 14 days)
- Calculate fines ($0.50/day after 14 days)

## Files
| File | Purpose |
|------|---------|
| `LibraryBook.h` | Class declaration |
| `LibraryBook.cpp` | Class implementation |
| `Functions.h` | External function declarations |
| `Functions.cpp` | External function definitions |
| `main.cpp` | Main menu and program entry |

## How to Compile & Run
```bash
g++ main.cpp LibraryBook.cpp Functions.cpp -o library
./library
```

## Fine Policy
- Books are due in **14 days**
- Fine: **$0.50 per extra day**
