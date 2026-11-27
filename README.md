# Library Catalog Management System (LCMS)

A C++ console application for managing books, borrowers and a hierarchical category tree. Built from scratch with custom data structures (a dynamic vector and a tree) instead of the STL containers.

## Features

- **Books:** add, edit, remove and find books by title; import from and export to CSV files.
- **Borrowers:** borrow and return books with automatic tracking of available copies; keep a borrowing history per book and list the books held by a borrower.
- **Categories:** create and remove categories and sub-categories, display the category tree, and list every book under a category.
- **Custom data structures:** `MyVector` (dynamic array) and `Tree` (category hierarchy).
- **Command-line interface** with commands such as `import`, `addBook` and `findBook`.

## Project structure

```
.
├── book.cpp / book.h          # Book class
├── borrower.cpp / borrower.h  # Borrower class
├── lcms.cpp / lcms.h          # Catalog logic
├── Tree.cpp / tree.h          # Category tree
├── myvector.h                 # Custom dynamic vector
├── main.cpp                   # CLI entry point
└── makefile                   # Build instructions
```

## Build and run

```bash
git clone https://github.com/rz2557/Library-Management-System.git
cd Library-Management-System
make
./lcms
```

Requires `g++` with C++11 support. The makefile enables AddressSanitizer and UBSan; comment out that line if your environment doesn't support them.

## Commands

| Command | Description |
|---|---|
| `import <file_name>` | Import books from a CSV file |
| `export <file_name>` | Export all books to a file |
| `findBook <title>` | Search for a book by title |
| `findAll <category>` | List all books in a category |
| `addBook` | Add a new book |
| `editBook <title>` | Edit a book's details |
| `removeBook <title>` | Remove a book |
| `borrowBook <title>` | Borrow a book |
| `returnBook <title>` | Return a borrowed book |
| `listCurrentBorrowers <title>` | List current borrowers of a book |
| `listAllBorrowers <title>` | List everyone who has borrowed the book |
| `listBooks <borrower_name,borrower_id>` | List books borrowed by a borrower |
| `addCategory <path>` | Add a category or sub-category |
| `removeCategory <path>` | Remove a category |
| `findCategory <path>` | Search for a category |
| `list` | Display the category tree |
| `help` | Show all commands |
| `exit` | Exit |

## CSV format

```
Title,Author,ISBN,Publication year,Category,Total copies,Available copies
The C++ Programming Language,Bjarne Stroustrup,9780321563842,2013,Programming/CPP,5,3
```

## Possible extensions

- Due dates and overdue fines
- A GUI or web interface
- A persistent borrower database
