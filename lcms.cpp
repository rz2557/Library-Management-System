#include <fstream> 
#include<iostream> 
#include "lcms.h"  
using namespace std; 

// Constructor for LCMS class, takes a string name
LCMS::LCMS(string name)
{
    libTree = new Tree(name); // Initialize a new Tree object with the provided name
}

// Destructor for LCMS class
LCMS::~LCMS()
{
    delete this->libTree; // Delete the Tree object
    for(int i = 0; i< this->borrowers.size(); i++) // Loop through the borrowers vector
    {
        delete this->borrowers[i]; // Delete each borrower in the vector
    }
}

// Import books from a file
int LCMS::import(string path) 
{
    ifstream my_file(path); // Open the file at the given path for reading

    if (!my_file.is_open()) { // Check if the file was not opened successfully
        throw runtime_error("File with the provided path could not open."); // Throw an exception
    }

    string line;
    getline(my_file, line); // Skip the header line

    int count = 0; // Initialize a counter for the records

    while (getline(my_file, line)) { // Read each line of the file
        MyVector<string> fields; // Vector to hold the fields from the line
        size_t pos = 0, nextPos = 0; // Initialize position variables for parsing

        // Loop through the line to parse fields
        while (pos < line.size()) {
            if (line[pos] == '"') { // If the field is quoted
                nextPos = line.find('"', pos + 1); // Find the end quote
                fields.push_back(line.substr(pos + 1, nextPos - pos - 1)); // Extract and add the field to the vector
                pos = nextPos + 2; // Move past the quote and comma
            } else { // For non-quoted fields
                nextPos = line.find(',', pos); // Find the next comma
                if (nextPos == string::npos) nextPos = line.size(); // If no comma found, set to end of line
                fields.push_back(line.substr(pos, nextPos - pos)); // Extract and add the field to the vector
                pos = nextPos + 1; // Move past the comma
            }
        }

        // Extract individual fields
        string Title = fields[0];
        string Author = fields[1];
        string ISBN = fields[2];
        int Pub_year, total_copies, available_copies;

        // Convert string fields to integers where necessary
        try {
            Pub_year = stoi(fields[3]); // Convert publication year
            total_copies = stoi(fields[5]); // Convert total copies
            available_copies = stoi(fields[6]); // Convert available copies
        } catch (const exception& e) { // Catch and handle conversion errors
            cerr << "Error converting string to int: " << e.what() << endl;
            continue; // Skip to the next line/record on error
        }

        string book_Category = fields[4]; // Extract the book category

        Node* ptr = libTree->createNode(book_Category); // Create a node for the category if it doesn't exist
        bool notfound = true; // Flag to track if the book is already in the catalog
        for (int i = 0; i < ptr->books.size(); i++) { // Check existing books
            if (ptr->books[i]->title == Title) {
                notfound = false; // Book is found, set flag to false
                break; // Exit the loop
            }
        }

        if (notfound) // If the book was not found
        {
            Book* B1 = new Book(Title, Author, ISBN, Pub_year, total_copies, available_copies); // Create a new Book object
            ptr->books.push_back(B1); // Add the book to the category's book list

            Node* Node_path = ptr;

            // Update the book count for the category and its parents
            while (Node_path != nullptr) 
            {
                libTree->updateBookCount(Node_path, 1); // Increase the book count by 1
                Node_path = Node_path->parent; // Move to the parent node
            }
            count++; // Increment the import count
        }
    }
    cout << count << " records have been imported" << endl; // Print the import count

    my_file.close(); // Close the file
    return count; // Return the number of records imported
}

// Helper function to export data of a node and its children to a file
void LCMS::exportData_helper(Node* node, ofstream& out_file, int& expo_count)
{
    if (node->children.empty()) // If the node has no children
    {
        expo_count += libTree->exportData(node, out_file); // Export the data for this node
        return;
    }
    else // If the node has children
    {
        expo_count += libTree->exportData(node, out_file); // Export the data for this node
        for (int i = 0; i < node->children.size(); i++) // Recursively export data for each child
        {
            exportData_helper(node->children[i], out_file, expo_count); 
        }
    }
}

// Export all book data to a file
void LCMS::exportData(string path) 
{
    int expo_count = 0; // Initialize the export count
    ofstream out_file(path); // Open the file at the given path for writing
    if (out_file.is_open()) // If the file was opened successfully
    {
        // Write the header line to the file
        out_file << "Title" << "," << "Author" << "," << "ISBN" << "," << "Publication year" << "," << "Category" << "," << "Total copies" << "," << "Available copies" << endl;
        exportData_helper(libTree->getRoot(), out_file, expo_count); // Export data starting from the root node
        cout << expo_count << " records have been successfully exported to " << path << endl; // Print the export count
    }
    else // If the file could not be opened
    {
        throw runtime_error("file could not Export"); // Throw an exception
    }
}

// Display all books of a given category
void LCMS::findAll(string category) 
{
    Node* ptr = libTree->getNode(category); // Find the node for the given category

    if (ptr != nullptr) // If the category node was found
    {
        libTree->printAll(ptr); // Print all books in the category
        cout << ptr->bookCount << " records found" << endl; // Print the number of books found
    }
    else // If the category node was not found
    {
        throw runtime_error("category not found!"); // Throw an exception
    }
}

// Helper function to find a book by title
Book* LCMS::find_helper(Node *node, const string& bookTitle)
{
    if (node == nullptr) return nullptr; // If the node is null, return null (base case)

    if (node->children.empty()) // If the node has no children (leaf node)
    {
        // Search for the book in the current node's books
        for (int i = 0; i < node->books.size(); i++) 
        {
            if (node->books[i]->title == bookTitle) 
            {
                return node->books[i]; // If found, return the book
            }
        }
    }

    // If the node has children, search recursively in each child
    for (int i = 0; i < node->children.size(); i++) {
        Book* foundBook = find_helper(node->children[i], bookTitle);
        if (foundBook != nullptr) 
        {
            return foundBook; // If found, return the book
        }
    }

    return nullptr; // If not found, return null
}

// Find a book by title and display its details
void LCMS::findBook(string bookTitle) 
{
    Book* foundBook = find_helper(libTree->getRoot(), bookTitle); // Use helper to find the book
    
    if (foundBook != nullptr) // If the book was found
    {
        // Display book details
        cout << "Book found in the Library: " << endl;
        cout << "============================================================================" << endl;
        foundBook->display();
    } 
    else // If the book was not found
    {
        // Display a not found message
        cout << "Book titled '" << bookTitle << "' not found." << endl;
    }
}

// Add a new book to the catalog
void LCMS::addBook() 
{
    // Variables to hold book information
    string Title, Author, ISBN, Category, pub_year, total_copies_str, available_copies_str;
    int total_copies, available_copies;

    // Prompt user for book information
    cout << "Enter Title: ";
    getline(cin, Title);
    cout << "Enter Author(s): ";
    getline(cin, Author);
    cout << "Enter ISBN: ";
    cin >> ISBN;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    // Get publication year, total copies, and available copies
    cout << "Enter publication year: ";
    getline(cin, pub_year);
    cout << "Enter number of total copies: ";
    getline(cin, total_copies_str);
    cout << "Enter number of available copies: ";
    getline(cin, available_copies_str);

    // Try converting string inputs to integers
    try {
        total_copies = stoi(total_copies_str);
        available_copies = stoi(available_copies_str);
    } catch (const invalid_argument& e) 
    {
        // If conversion fails, display an error and abort operation
        cout << "Invalid input for numbers. Operation aborted." << endl;
        return;
    }

    // Ensure available copies do not exceed total copies
    if (available_copies > total_copies) {
        cout << "Error: Number of available copies cannot exceed the total number of copies." << endl;
        return;
    }

    // Get category from user
    cout << "Enter Category: ";
    getline(cin, Category);

    // Create a node for the category if it doesn't exist
    Node* ptr = libTree->createNode(Category);

    // Check if the book already exists in the catalog
    bool notfound = true;
    for (int i = 0; i < ptr->books.size(); i++) {
        if (ptr->books[i]->title == Title) {
            notfound = false;
            break;
        }
    }

    // If the book does not exist, add it to the catalog
    if (notfound) {
        Book* B2 = new Book(Title, Author, ISBN, stoi(pub_year), total_copies, available_copies);
        ptr->books.push_back(B2);

        // Update book count for the category and its parents
        Node* Node_path = ptr;

        while (Node_path != nullptr) 
        {
            libTree->updateBookCount(Node_path, 1);
            Node_path = Node_path->parent;
        }

        // Confirm book addition
        cout << Title << " has been successfully added into the catalog." << endl;
    } else {
        // If book already exists, inform the user
        cout << "Book with the title \"" << Title << "\" already exists in the catalog." << endl;
    }
}

// Edit the details of a book
void LCMS::editBook(string bookTitle) 
{
    // Find the book in the catalog
    Book* foundBook = find_helper(libTree->getRoot(), bookTitle);
    
    // If the book is not found, inform the user and exit
    if (foundBook == nullptr)
    {
        cout << "Book titled '" << bookTitle << "' not found." << endl;
        return;
    }
    
    int choice = 0;
    do {
        // Display edit menu
        cout << "\nEdit Book Menu:" << endl;
        cout << "1. Edit Title" << endl;
        cout << "2. Edit Author" << endl;
        cout << "3. Edit ISBN" << endl;
        cout << "4. Edit Publication Year" << endl;
        cout << "5. Edit Total Copies" << endl;
        cout << "6. Edit Available Copies" << endl;
        cout << "7. Exit" << endl;
        
        // Prompt user for choice
        cout << "Choose the field that you want to edit: ";
        cin >> choice;
        
        // Process user choice
        switch (choice)
        {
            case 1: // Edit title
            {
                cout << "Enter title: ";
                cin.ignore();
                getline(cin, foundBook->title);
                break;
            }
            case 2: // Edit author
            {
                cout << "Enter author: ";
                cin.ignore();
                getline(cin, foundBook->author);
                break;
            }
            case 3: // Edit ISBN
            {
                cout << "Enter ISBN: ";
                cin.ignore();
                getline(cin, foundBook->isbn);
                break;
            }
            case 4: // Edit publication year
            {
                cout << "Enter publication year: ";
                cin >> foundBook->publication_year;
                break;
            }
            case 5: // Edit total copies
            {
                cout << "Enter total copies: ";
                cin >> foundBook->total_copies;
                break;
            }
            case 6: // Edit available copies
            {
                cout << "Enter available copies: ";
                cin >> foundBook->available_copies;
                break;
            }
            case 7: // Exit edit menu
            {
                cout << "Exiting edit menu." << endl;
                break;
            }
            default: // Handle invalid choices
            {
                cout << "Invalid choice. Please try again." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.clear();
                break;
            }
        }
    } while (choice != 7); // Continue until user exits
}

// Process a book borrowing operation
void LCMS::borrowBook(string bookTitle) 
{
    // Find the book in the catalog
    Book* book = find_helper(libTree->getRoot(), bookTitle);
    if (book == nullptr) 
    {
        // Inform the user if the book is not found and exit
        cout << "Book titled '" << bookTitle << "' not found in the Library." << endl;
        return;
    }

    // If the book is found and there are available copies
    if (book != nullptr && book->available_copies > 0)
    {
        // Variables to hold borrower information
        string name, id;

        // Prompt user for borrower information
        cout << "Enter Borrower's name: ";
        cin >> name;

        cout << "Enter Borrower's ID: ";
        cin >> id;

        // Create a new borrower object
        Borrower* Borro = new Borrower(name, id);
        bool found = false;
        // Check if the borrower already has the book
        for (int i = 0; i < book->currentBorrowers.size(); i++)
        {
            if (book->currentBorrowers[i]->name == Borro->name && book->currentBorrowers[i]->id == Borro->id)
            {
                found = true;
                break;
            }
        }

        if (!found) // If the borrower does not already have the book
        {
            // Add the borrower to the book's current and all borrowers list
            book->currentBorrowers.push_back(Borro);
            Borro->books_borrowed.push_back(book);

            found = false;
            // Check if the borrower is new to the library
            for (int i = 0; i < borrowers.size(); i++)
            {
                if (borrowers[i]->name == Borro->name && borrowers[i]->id == Borro->id)
                {
                    found = true;
                    break;
                }
            }

            if (!found) // If the borrower is new, add them to the library's borrowers list
            {
                borrowers.push_back(Borro);
            }

            found = false;
            // Check if the borrower has ever borrowed this book before
            for (int i = 0; i < book->allBorrowers.size(); i++)
            {
                if (book->allBorrowers[i]->name == Borro->name && book->allBorrowers[i]->id == Borro->id)
                {
                    found = true;
                    break;
                }
            }

            if (!found) // If this is the first time, add the borrower to the book's all borrowers list
            {
                book->allBorrowers.push_back(Borro);
            }

            // Update the book's available copies and confirm the borrowing
            book->available_copies--;
            cout << "Book " << book->title << " has been issued to " << name << endl;
        }
        else // If the borrower already has the book
        {
            cout << " The Book " << book->title << " is already issued to " << name << endl;
            delete Borro; // Delete the newly created borrower object to avoid memory leak
        }
    }
    else // If no available copies of the book
    {
        cout << "Book with the provided name " << book->title << " is not available Now!" << endl;
    }
}

// Process a book return operation
void LCMS::returnBook(string bookTitle) 
{
    // Find the book in the catalog
    Book* foundBook = find_helper(libTree->getRoot(), bookTitle);
    if (foundBook == nullptr) {
        // Inform the user if the book is not found and exit
        cout << "Book titled '" << bookTitle << "' not found in the Library." << endl;
        return;
    }

    // Variables to hold borrower information
    string name, id;
    cout << "Enter Borrower's name: ";
    cin >> name;

    cout << "Enter Borrower's ID: ";
    cin >> id;

    Borrower* b_ptr = nullptr;
    // Search for the borrower in the book's current borrowers list
    for (int i = 0; i < foundBook->currentBorrowers.size(); i++) {
        if (foundBook->currentBorrowers[i]->name == name && foundBook->currentBorrowers[i]->id == id) {
            b_ptr = foundBook->currentBorrowers[i];
            foundBook->currentBorrowers.erase(i); // Remove the borrower
            break;
        }
    }

    if (b_ptr != nullptr) // If the borrower is found
    {
        // Search for the book in the borrower's borrowed books list and remove it
        for (int i = 0; i < b_ptr->books_borrowed.size(); i++) {
            if (b_ptr->books_borrowed[i]->title == bookTitle) {
                b_ptr->books_borrowed.erase(i);
                cout << "Book has been successfully returned!" << endl;
                foundBook->available_copies++; // Update the book's available copies
                return;
            }
        }
    } else {
        // If the borrower was not found in the book's current borrowers list
        cout << "No record of the borrower borrowing this book." << endl;
    }
}

// List the current borrowers of a book
void LCMS::listCurrentBorrowers(string bookTitle) 
{
    // Find the book in the catalog
    Book* book = find_helper(libTree->getRoot(), bookTitle);
    if (book == nullptr) 
    {
        // Inform the user if the book is not found and exit
        cout << "Book titled '" << bookTitle << "' not found in the Library." << endl;
        return;
    }

    // List each current borrower of the book
    for (int i = 0; i < book->currentBorrowers.size(); i++)
    {
        cout << i + 1 << "." << book->currentBorrowers[i]->name << "(" << book->currentBorrowers[i]->id << ")" << endl;
    }
}

// List all borrowers that have ever borrowed a book
void LCMS::listAllBorrowers(string bookTitle) 
{
    // Find the book in the catalog
    Book* book = find_helper(libTree->getRoot(), bookTitle);
    if (book == nullptr) 
    {
        // Inform the user if the book is not found and exit
        cout << "Book titled '" << bookTitle << "' not found in the Library." << endl;
        return;
    }

    // List each borrower that has ever borrowed the book
    for (int i = 0; i < book->allBorrowers.size(); i++)
    {
        cout << i + 1 << "." << book->allBorrowers[i]->name << "(" << book->allBorrowers[i]->id << ")" << endl;
    }
}

// Display books a borrower has ever borrowed
void LCMS::listBooks(string borrower_name_id) 
{
    // Parse the borrower's name and ID from the input string
    int pos = 0; // Initialize starting position
    int nextPos = borrower_name_id.find(',', pos); // Find the delimiter position
    if (nextPos == string::npos) 
    {
        // Inform the user of the invalid format and exit
        cout << "Invalid input format." << endl;
        return;
    }

    // Extract the borrower's name and ID
    string name = borrower_name_id.substr(pos, nextPos - pos);
    string id = borrower_name_id.substr(nextPos + 1);

    Borrower* ptr = nullptr; // Initialize pointer to null
    // Search for the borrower in the library's borrowers list
    for (int i = 0; i < borrowers.size(); i++) 
    {
        if (name == borrowers[i]->name && id == borrowers[i]->id) {
            ptr = borrowers[i]; // If found, set the pointer to the borrower
            break;
        }
    }

    if (ptr == nullptr) {
        // Inform the user if the borrower is not found and exit
        cout << "Borrower not found." << endl;
        return;
    }

    // If the borrower has borrowed books, list them
    if (ptr->books_borrowed.empty()) {
        cout << "This borrower has not borrowed any books." << endl;
    } 
    else 
    {
        // List each book borrowed by the borrower
        cout << "Books borrowed by " << name << " (" << id << ")" << ": " << endl;
        for (int i = 0; i < ptr->books_borrowed.size(); i++) 
        {
            cout << i + 1 << ": " << ptr->books_borrowed[i]->title << endl;
        }
    }
}

// Helper function to remove a book from the catalog
bool LCMS::removeBook_helper(Node* node, const string& bookTitle)
{
    if (node == nullptr) 
    {
        return false; // If the node is null, the book is not found here
    }

    for (int i = 0; i < node->books.size(); ++i) 
    {
        if (node->books[i]->title == bookTitle) 
        {
            // Update book count for the category and its parents before removing the book
            Node* Node_path = node;
            while (Node_path != nullptr) 
            {
                libTree->updateBookCount(Node_path, -1);
                Node_path = Node_path->parent;
            }
            delete node->books[i]; // Delete the book object
            node->books.erase(i); // Remove the book from the vector
            return true; // Indicate the book was found and removed
        }
    }

    // If the book is not found in the current node, search recursively in children
    bool removed = false;
    for (int i = 0; !removed && i < node->children.size(); ++i) {
        removed = removeBook_helper(node->children[i], bookTitle);
    }

    return removed; // Return true if the book was removed in any part of the subtree
}

// Remove a book from the catalog
void LCMS::removeBook(string bookTitle)
{
    // Check if the book exists in the catalog
    bool bookExists = find_helper(libTree->getRoot(), bookTitle) != nullptr;

    if (bookExists) // If the book exists
    {
        string response;
        do {
            // Prompt the user for confirmation to delete the book
            cout << "Are you sure you want to delete the book \"" << bookTitle << "\" (yes/no): ";
            cin >> response;
            
            // Convert the response to lowercase for comparison
            transform(response.begin(), response.end(), response.begin(), ::tolower);
            
            if (response == "yes") {
                bool removed = removeBook_helper(libTree->getRoot(), bookTitle); // Attempt to remove the book
                if (removed) {
                    // Confirm book removal if successful
                    cout << "Book " << bookTitle << " has been deleted successfully." << endl;
                } else {
                    // Inform the user of an error if the book could not be removed
                    cout << "An error occurred. Book could not be removed." << endl;
                }
                break; // Exit the loop after handling yes or no
            } else if (response == "no") {
                // Cancel book deletion if the user responds no
                cout << "Book deletion canceled." << endl;
                break;
            } else {
                // Prompt the user to provide a valid response if the input was invalid
                cout << "Invalid response. Please answer 'yes' or 'no'." << endl;
            }
        } while (response != "yes" && response != "no"); // Repeat until a valid response is provided
    } 
    else // If the book does not exist
    {
        // Inform the user that the book was not found
        cout << "Book titled '" << bookTitle << "' not found." << endl;
    }
}

// Add a new category to the catalog
void LCMS::addCategory(string category) 
{
    libTree->createNode(category); // Create a new node for the category if it doesn't exist
    cout << category << " has been successfully added." << endl; // Confirm category addition
}

// Find a category in the catalog
void LCMS::findCategory(string category) 
{
    Node* node_ptr = libTree->getNode(category); // Find the node for the category
    if (node_ptr != nullptr) // If the category node was found
    {
        cout << "category " << category << " was found in the catalog" << endl; // Confirm category was found
    }
    else // If the category node was not found
    {
        cout << "No such " << category << " does not found in the catalog" << endl; // Inform the user the category does not exist
    }
}

// Remove a category from the catalog
void LCMS::removeCategory(string category) 
{
    Node* node_ptr = nullptr;
    node_ptr = libTree->getNode(category); // Find the node for the category
    if (node_ptr != nullptr) // If the category node was found
    {
        libTree->remove(node_ptr->parent, node_ptr->name); // Remove the category node
        cout << category << " has been successfully deleted." << endl; // Confirm category deletion
    }
    else // If the category node was not found
    {
        throw runtime_error("category not found"); // Throw an exception
    }
}

// Edit the name of a category in the catalog
void LCMS::editCategory(string category) 
{
    Node* node_ptr = libTree->getNode(category); // Find the node for the category
    string new_name;
    cout << "Enter the new name: "; // Prompt user for the new name
    cin >> new_name;
    node_ptr->name = new_name; // Update the category name
    cout << "Category name edited!" << endl; // Confirm category name edit
}
