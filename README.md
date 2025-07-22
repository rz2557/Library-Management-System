# Library Catalog Management System (LCMS)

A **C++ console-based library management system** designed to manage books, borrowers, and hierarchical categories. This project implements custom data structures (e.g., dynamic vectors and trees) to manage and search books efficiently.  

---

## **Features**
- **Book Management**  
  - Add, edit, remove, or find books by title.
  - Import book data from CSV files and export the catalog to files.
  - Display detailed book information.

- **Borrower Management**  
  - Borrow and return books with automatic tracking of available copies.
  - Maintain a history of all borrowers per book.
  - Display books borrowed by a specific borrower.

- **Category Management**  
  - Create and remove categories/sub-categories.
  - Display the category tree structure.
  - List all books within a specific category or sub-category.

- **Custom Data Structures**  
  - **`MyVector`** – A custom vector implementation for dynamic storage.
  - **`Tree`** – A tree-based structure to organize categories and books.

- **Command-line Interface**  
  - Interactive CLI to run commands like `import`, `addBook`, `findBook`, etc.

---

## **Project Structure**
```
.
├── book.cpp / book.h         # Book class
├── borrower.cpp / borrower.h # Borrower class
├── lcms.cpp / lcms.h         # Library Catalog Management System logic
├── tree.cpp / tree.h         # Tree structure for categories
├── myvector.h                # Custom dynamic vector
├── main.cpp                  # CLI entry point
├── makefile                  # Build instructions
```

---

## **Commands**

Once you run the program, you can use the following commands:

| Command                               | Description |
|---------------------------------------|-------------|
| `import <file_name>`                  | Import books from a CSV file |
| `export <file_name>`                  | Export all books to a file |
| `findBook <title>`                    | Search for a book by title |
| `findAll <category>`                  | List all books in a category |
| `addBook`                             | Add a new book |
| `editBook <title>`                    | Edit a book's details |
| `removeBook <title>`                  | Remove a book |
| `borrowBook <title>`                  | Borrow a book |
| `returnBook <title>`                  | Return a borrowed book |
| `listCurrentBorrowers <title>`        | List current borrowers of a book |
| `listAllBorrowers <title>`            | List all borrowers who ever borrowed the book |
| `listBooks <borrower_name,borrower_id>` | List all books borrowed by a borrower |
| `addCategory <path>`                  | Add a category or sub-category |
| `removeCategory <path>`               | Remove a category |
| `findCategory <path>`                 | Search for a category |
| `list`                                | Display the category tree |
| `help`                                | Show all commands |
| `exit`                                | Exit the system |

---

## **Installation & Usage**

### **1. Clone the Repository**
```bash
git clone https://github.com/<your-username>/Library-Management-System.git
cd Library-Management-System
```

### **2. Compile**
```bash
make
```

### **3. Run**
```bash
./lcms
```

---

## **Example CSV Format**

To import books, the CSV should have the following structure:
```
Title,Author,ISBN,Publication year,Category,Total copies,Available copies
The C++ Programming Language,Bjarne Stroustrup,9780321563842,2013,Programming/CPP,5,3
```

---

## **Future Enhancements**
- Add due dates and overdue fine calculations.
- Introduce a GUI or web interface.
- Implement persistent borrower database storage.

---

