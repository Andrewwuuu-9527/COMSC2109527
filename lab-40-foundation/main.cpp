// COMSC-210 | Lab 40 | Andrew
#include <iostream>

#include <fstream>

#include <string>

#include <vector>

#include <unordered_map>

#include <queue>

#include <stack>

#include <map>

#include <limits>

using namespace std;

// Define a structure to represent a book in the library
struct Book {
    string isbn;
    string title;
    string author;
    int year;
    bool isCheckedOut;
};

// Define a structure to represent a transaction (checkout or return)
struct Transaction {
    string isbn;
    string action; // "checkout" or "return"
    string user;
};

int main() {
    vector < Book > libraryCatalog;
    unordered_map < string, int > isbnIndex; // Create a hash table to map ISBN to index in the catalog
    map < string, queue<string> > waitlists;
    stack < Transaction > history;

    ifstream fin("books.txt");
    if (!fin) {
        cout << "Error opening books.txt" << endl;
        return 1;
    }

    string i, t, a;
    int y;
    while (fin >> i >> t >> a >> y) {
        Book b = {
            i,
            t,
            a,
            y,
            false
        };
        libraryCatalog.push_back(b);
        // Store the index of the book in the catalog for quick lookup by ISBN
        isbnIndex[i] = libraryCatalog.size() - 1;
    }
    fin.close();

    cout << "Successfully loaded " << libraryCatalog.size() << " books." << endl;

    int choice = 0;
    do {
        cout << "\n--- Community Library Menu ---\n";
        cout << "1. Search book by ISBN\n";
        cout << "2. Display all books\n";
        cout << "3. Check out a book\n";
        cout << "4. Return a book\n";
        cout << "5. Undo last action\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice; 

        // Check for invalid input (non-integer or out of range)
        if (cin.fail()) {
            cin.clear();    // clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');    // discard invalid input
            cout << "Invalid input! Please enter a number from 1 to 6.\n";
            continue;   // skip the rest of the loop and prompt for input again
        }

        switch (choice) {
        case 1: {
            string searchIsbn;
            cout << "Enter ISBN to search: ";
            cin >> searchIsbn;
            if (isbnIndex.find(searchIsbn) != isbnIndex.end()) {
                int idx = isbnIndex[searchIsbn];
                cout << "FOUND: " << libraryCatalog[idx].title <<
                    " by " << libraryCatalog[idx].author <<
                    " (" << libraryCatalog[idx].year << ")" << endl;
            } else {
                cout << "Book NOT found in system.\n";
            }
            break;
        }

        case 2: {
            cout << "\n--- Book Catalog ---\n";
            for (const auto & b: libraryCatalog) {
                cout << b.isbn << " | " << b.title << " | " << b.author << endl;
            }
            break;
        }

        case 3: {
            string searchIsbn, userName;
                cout << "Enter ISBN to check out: ";
                cin >> searchIsbn;

                if (isbnIndex.find(searchIsbn) != isbnIndex.end()) {
                    int idx = isbnIndex[searchIsbn];
                    if (!libraryCatalog[idx].isCheckedOut) {
                        // Book is available, check it out
                        libraryCatalog[idx].isCheckedOut = true;
                        history.push({searchIsbn, "CHECKOUT", "System"});
                        cout << "Book checked out successfully!\n";
                    } else {
                        // Book is already checked out, add user to waitlist
                        cout << "Book is currently checked out. Enter your name to join waitlist: ";
                        cin >> userName;
                        waitlists[searchIsbn].push(userName);
                        cout << "Added to waitlist. You are number " 
                             << waitlists[searchIsbn].size() << " in line.\n";
                    }
                } else {
                    cout << "Book not found.\n";
                }
                break;
                    
        }

        case 4: {
                string searchIsbn;
                cout << "Enter ISBN to return: ";
                cin >> searchIsbn;

                if (isbnIndex.find(searchIsbn) != isbnIndex.end()) {
                    int idx = isbnIndex[searchIsbn];
                    if (libraryCatalog[idx].isCheckedOut) {
                        libraryCatalog[idx].isCheckedOut = false;
                        history.push({searchIsbn, "RETURN", "System"});
                        cout << "Book returned.\n";

                        // Check if there is a waitlist for this book
                        if (!waitlists[searchIsbn].empty()) {
                            string nextUser = waitlists[searchIsbn].front();
                            waitlists[searchIsbn].pop();
                            // Auto-check out the book to the next user in the waitlist
                            libraryCatalog[idx].isCheckedOut = true;
                            history.push({searchIsbn, "CHECKOUT", nextUser});
                            cout << "Auto-checked out to next person in waitlist: " << nextUser << "\n";
                        }
                    } else {
                        cout << "This book is not currently checked out.\n";
                    }
                } else {
                    cout << "Book not found.\n";
                }
                break;
        }

        case 5: {
            if (history.empty()) {
                    cout << "No actions to undo.\n";
                } else {
                    Transaction lastAction = history.top();
                    history.pop();
                    
                    int idx = isbnIndex[lastAction.isbn];
                    if (lastAction.action == "CHECKOUT") {
                        libraryCatalog[idx].isCheckedOut = false;
                        cout << "Undo: Checkout reversed. Book is available.\n";
                        
                        if (lastAction.user != "System") {
                            waitlists[lastAction.isbn].push(lastAction.user);
                            cout << "User " << lastAction.user << " has been returned to the waitlist.\n";
                        }
                    } 
                    else if (lastAction.action == "RETURN") {
                        libraryCatalog[idx].isCheckedOut = true;
                        cout << "Undo: Return reversed. Book is checked out again.\n";
                    }
                }
                break;
        }

        case 6:
            cout << "Exiting system. Goodbye!\n";
            break;
        default:
            cout << "This feature is coming soon!\n";
        }
    } while (choice != 6);

    return 0;
}