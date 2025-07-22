#include <iostream> 
#include "tree.h" 
#include <fstream> 

// Constructor for the Node class
Node::Node(string name)
{
    this->name = name; // Initialize the node's name
    this->parent = NULL; // Set the parent pointer to NULL indicating no parent
    this->bookCount = 0; // Initialize the book count to 0
}

// Method to retrieve the category path for a node
string Node::getCategory(Node* node) 
{
    if (node->parent && node->parent->parent == NULL) { // If the node is a direct child of the root
        return node->name; // Return only the node's name
    }
    else if (node->parent == NULL) { // If the node is the root
        return ""; // Return an empty string
    }
    string parentPath = getCategory(node->parent); // Recursively get the parent's category path
    return parentPath.empty() ? node->name : parentPath + "/" + node->name; // Construct the full path with slashes
}

// Destructor for the Node class
Node::~Node()
{
    for (int i = 0; i < this->children.size(); i++) // Loop through the children vector
    {
        delete this->children[i]; // Delete each child node
    }

    for (int i = 0; i < this->books.size(); i++) // Loop through the books vector
    {
        delete this->books[i]; // Delete each book
    }
}

// Constructor for the Tree class
Tree::Tree(string rootName)
{
    this->root = new Node(rootName); // Create a new root node with the specified name
}

// Destructor for the Tree class
Tree::~Tree()
{
    delete this->root; // Delete the root node, which should trigger deletion of all child nodes recursively
}

// Method to get the root node of the tree
Node* Tree::getRoot()
{
    return this->root; // Return the root node pointer
}

// Method to insert a new child node under a given node
void Tree::insert(Node* node, string name) 
{
    for (int i = 0; i < node->children.size(); i++) // Loop through the children of the node
    {
        if (node->children[i]->name == name) // Check if a child with the given name already exists
        {
            throw runtime_error("Node child already exists"); // If so, throw an error
            return; // Exit the function
        }
    }

    Node* ptr = new Node(name); // Create a new Node with the given name
    node->children.push_back(ptr); // Add the new Node to the children vector
    ptr->parent = node; // Set the parent of the new Node
}

// Method to remove a specific child node from a given node
void Tree::remove(Node* node, string child_name) 
{
    if (node != nullptr) // Ensure the node is not null
    {
        for (int i = 0; i < node->children.size(); ++i) // Loop through the children
        {
            if (node->children[i]->name == child_name) // If the child is found
            {
                int child_bookcount = node->children[i]->bookCount; // Store the book count of the child
                
                delete node->children[i]; // Delete the child node
                
                node->children.erase(i); // Remove the child from the vector

                // Update the book count for the current node and all ancestors
                for (Node* Node_path = node; Node_path != nullptr; Node_path = Node_path->parent) 
                {
                    Node_path->bookCount -= child_bookcount; // Subtract the child's book count
                }

                return; // Exit the function
            }
        }

        throw runtime_error("Child not found!"); // If the child was not found, throw an error
    }
}

// Method to check if a given node is the root of the tree
bool Tree::isRoot(Node* node) 
{
    return node == this->root; // Return true if the node is the root, false otherwise
}

// Method to find a node given a path in the format category/sub-category/...
Node* Tree::getNode(string path)
{
    Node* currentNode = this->root; // Start with the root node
    int pos = 0; // Initialize the position in the path string

    // Loop to process each segment of the path
    while (true) 
    {
        int nextPos = path.find('/', pos); // Find the next '/' character
        string currentPart; // To hold the current segment of the path

        if (nextPos == string::npos) // If this is the last segment
        {
            currentPart = path.substr(pos); // Get the segment
        } 
        else // If there are more segments
        {
            currentPart = path.substr(pos, nextPos - pos); // Get the current segment
        }

        bool found = false; // Flag to indicate if the child has been found

        // Search for a child with the current segment's name
        for (int i = 0; i < currentNode->children.size(); ++i) 
        {
            if (currentNode->children[i]->name == currentPart) // If found
            {
                currentNode = currentNode->children[i]; // Move to the found child
                found = true; // Set the flag
                break; // Exit the loop
            }
        }

        if (!found) // If the child was not found
        {
            return nullptr; // The path is invalid, return nullptr
        }

        if (nextPos == string::npos) // If this was the last segment
        {
            return currentNode; // Return the found node
        }

        pos = nextPos + 1; // Move to the next segment
    }
}

// Method to create a node given a path
Node* Tree::createNode(string path)
{
    Node* currentNode = this->root; // Start with the root node
    int pos = 0; // Initialize the position in the path string

    // Loop to process each segment of the path
    while (true)
    {
        int nextPos = path.find('/', pos); // Find the next '/' character
        string currentPart; // To hold the current segment of the path

        if (nextPos == string::npos) // If this is the last segment
        {
            currentPart = path.substr(pos); // Get the segment
        }
        else // If there are more segments
        {
            currentPart = path.substr(pos, nextPos - pos); // Get the current segment
        }

        bool found = false; // Flag to indicate if the child has been found

        // Search for a child with the current segment's name
        for (int i = 0; i < currentNode->children.size(); ++i)
        {
            if (currentNode->children[i]->name == currentPart) // If found
            {
                currentNode = currentNode->children[i]; // Move to the found child
                found = true; // Set the flag
                break; // Exit the loop
            }
        }

        if (!found) // If the child was not found
        {
            insert(currentNode, currentPart); // Insert a new node with the segment's name
            currentNode = currentNode->children.back(); // Move to the newly created node
        }

        if (nextPos == string::npos) // If this was the last segment
        {
            return currentNode; // Return the newly created or found node
        }

        pos = nextPos + 1; // Move to the next segment
    }
}

// Method to get a child node by name given a parent node
Node* Tree::getChild(Node *ptr, string childname)
{
    // Search for a child with the specified name
    for (int i = 0; i < ptr->children.size(); i++)
    {
        if (ptr->children[i]->name == childname) // If found
        {
            return ptr->children[i]; // Return the child node
        }
    }
    return nullptr; // If not found, return nullptr
}

// Method to update the book count of a node
void Tree::updateBookCount(Node *ptr, int offset)
{
    if (ptr == nullptr) // If the node does not exist
    {
        throw runtime_error("Category does not exist."); // Throw an error
    }
    else
    {
        ptr->bookCount += offset; // Update the book count by the specified offset
    }
}

// Method to find a book by title in a given node
Book* Tree::findBook(Node *node, string bookTitle)
{
    for (int i = 0; i < node->books.size(); i++) // Search the node's books
    {
        if (node->books[i]->title == bookTitle) // If the book is found
        {
            return node->books[i]; // Return the book
        }
    }
    return nullptr; // If not found, return nullptr
}

// Method to remove a book by title from a given node
bool Tree::removeBook(Node* node, string bookTitle)
{
    if (node == nullptr) // If the node does not exist
    {
        return false; // Indicate failure
    }

    for (int i = 0; i < node->books.size(); i++) // Search the node's books
    {
        if (node->books[i]->title == bookTitle) // If the book is found
        {
            delete node->books[i]; // Delete the book
            node->books.erase(i); // Remove the book from the vector
            node->bookCount--; // Decrement the book count
            return true; // Indicate success
        }
    }

    // If the book is not found, throw an error
    throw runtime_error("Book with name " + bookTitle + " not found.");
}

// Method to print all books of a node and its children recursively
void Tree::printAll(Node *node)
{
    if (node->children.empty()) // If the node has no children
    {
        // Print each book's details
        for (int i = 0; i < node->books.size(); i++)
        {
            cout << "Title: " << node->books[i]->title << endl;
            cout << "Author(s): " << node->books[i]->author << endl;
            cout << "ISBN: " << node->books[i]->isbn << endl;
            cout << "Year: " << node->books[i]->publication_year << endl;
            cout << "============================================================================" << endl;
        }
    }
    else
    {
        // Print the books in the current node
        for (int i = 0; i < node->books.size(); i++)
        {
            cout << "Title: " << node->books[i]->title << endl;
            cout << "Author(s): " << node->books[i]->author << endl;
            cout << "ISBN: " << node->books[i]->isbn << endl;
            cout << "Year: " << node->books[i]->publication_year << endl;
            cout << "============================================================================" << endl;
        }

        // Recursively print the books in each child
        for (int i = 0; i < node->children.size(); i++)
        {
            printAll(node->children[i]);
        }
    }
}

// Method to check if a node is the last child of its parent
bool Tree::isLastChild(Node *ptr)
{
    // Check if the node is not the root and is the last child of its parent
    if (ptr != root && ptr == ptr->parent->children.back())
        return true; // Return true
    return false; // Otherwise, return false
}

// Method to print all categories/sub-categories of the tree
void Tree::print()
{
    print_helper("", "", root); // Call the helper function with the root node
}

// Helper function for printing the tree structure
void Tree::print_helper(string padding, string pointer, Node *node)
{
    if (node != nullptr) // If the node exists
    {
        // Print the node's name and book count
        cout << padding << pointer << node->name << "(" << node->bookCount << ")" << endl;

        if (node != root) // If the node is not the root
            padding += (isLastChild(node)) ? "   " : "│  "; // Adjust the padding based on whether the node is the last child

        // Recursively call the helper for each child
        for (int i = 0; i < node->children.size(); i++)
        {
            string marker = isLastChild(node->children[i]) ? "└──" : "├──"; // Choose the appropriate marker
            print_helper(padding, marker, node->children[i]);
        }
    }
}

// Method to export all books of a given node to a specific file
int Tree::exportData(Node *node, ofstream& file)
{
    int expo_count = 0; // Initialize the export count
    string category = node->getCategory(node); // Get the category path for the node
    for (int i = 0; i < node->books.size(); i++) // Iterate through each book
    {
        expo_count++; // Increment the export count
        int pos = 0;
        int nextpos = node->books[i]->title.find(",", pos);
        if (nextpos == string::npos) // If the title does not contain a comma
        {
            file << node->books[i]->title << ","; // Write the title as is
        }
        else
        {
            file << '"' << node->books[i]->title << '"' << ','; // Enclose the title in quotes
        }

        nextpos = node->books[i]->author.find(",", pos);
        if (nextpos == string::npos) // If the author does not contain a comma
        {
            file << node->books[i]->author << ","; // Write the author as is
        }
        else
        {
            file << '"' << node->books[i]->author << '"' << ','; // Enclose the author in quotes
        }

        // Write the remaining book details to the file
        file << node->books[i]->isbn << ",";
        file << to_string(node->books[i]->publication_year) << "," << category << ",";
        file << to_string(node->books[i]->total_copies) << ",";
        file << to_string(node->books[i]->available_copies) << endl;
    }
    return expo_count; // Return the count of exported books
}
