//============================================================================
// Name         : book.cpp
// Author       :Rishan Zeru
// Version      :
// Date Created : 06/04/2024
// Date Modified:
// Description  :
//============================================================================

#include "book.h"


// Constructor for the Book class, initializes a book with detailed information
Book :: Book(std::string title, std::string author, std::string isbn, int publication_year,int total_copies, int available_copies)
{
    this->title = title;
    this->author = author;
    this->isbn = isbn;
    this->publication_year = publication_year;
    this->total_copies = total_copies;
    this->available_copies = available_copies;
}


// Method to display detailed information about the book
void Book :: display()
{
    cout<<"Title: "<< this->title<<endl;
    cout<<"author(s): "<< this->author<<endl;
    cout<<"ISBN: "<<this->isbn<<endl;
    cout<<"Year: "<<this->publication_year<<endl;
    cout<<"total_copies: "<<this->total_copies<<endl;
    cout<<"available_copies: "<<this->available_copies<<endl;
    cout<<"============================================================================"<<endl;
}
