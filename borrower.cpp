#include "borrower.h"
#include <iostream>

// Constructor for the Borrower class
Borrower::Borrower(string name, string id)
{
    this->name = name; // Assign the provided name to the borrower's name attribute
    this->id = id; // Assign the provided id to the borrower's id attribute
}

// Method to list all books borrowed by this borrower
void Borrower::listBooks()
{
    cout << "Books borrowed by " << this->name << " (" << this->id << "): " << endl; // Print the borrower's name and id
    for (int i = 0; i < books_borrowed.size(); i++) // Iterate over all borrowed books
    {
        cout << i + 1 << ": " << books_borrowed[i]->title << endl; // Print each book's title, preceded by its ordinal number
    }
}

