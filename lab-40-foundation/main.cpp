// COMSC-210 | Lab 40 | Andrew
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

// Define a structure to represent a book in the library
struct Book {
    string isbn;
    string title;
    string author;
    int year;
    bool isCheckedOut;
};

int main() {
    vector<Book> libraryCatalog;
    unordered_map<string, int> isbnIndex;   // Create a hash table to map ISBN to index in the catalog

    ifstream fin("books.txt");
    if (!fin) {
        cout << "Error opening books.txt" << endl;
        return 1;
    }

    string i, t, a;
    int y;
    while (fin >> i >> t >> a >> y) {
        Book b = {i, t, a, y, false};
        libraryCatalog.push_back(b);
        // Store the index of the book in the catalog for quick lookup by ISBN
        isbnIndex[i] = libraryCatalog.size() - 1;
    }
    fin.close();

    cout << "Successfully loaded " << libraryCatalog.size() << " books." << endl;

    return 0;
}