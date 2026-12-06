// COMSC-210 | Lab 38 | Andrew
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
using namespace std;

const int TABLE_SIZE = 97;

// Function to calculate the hash index for a string
int gen_hash_index(const string& str) {
    int sum = 0;
    for (char c : str) {
        sum += (int)c;  // Add the ASCII value of the character to the sum
    }
    return sum % TABLE_SIZE;  // Return the hash index using the table size
}

// Returns true if found
bool search_key(map<int, list<string>>& table, const string& key) {
    int index = gen_hash_index(key);
    if (table.find(index) != table.end()) {
        for (const string& s : table[index]) {
            if (s == key) {
                return true;  // Key found
            }
        }
    }
    return false;  // Key not found
}

// Adds a key to the hash table
void add_key(map<int, list<string>>& table, const string& key) {
    int index = gen_hash_index(key);
    table[index].push_back(key);
}

// Removes a key from the hash table
bool remove_key(map<int, list<string>>& table, const string& key) {
    int index = gen_hash_index(key);
    if (table.find(index) != table.end()) {
        auto& lst = table[index];
        for (auto it = lst.begin(); it != lst.end(); ++it) {
            if (*it == key) {
                lst.erase(it);
                if (lst.empty()) table.erase(index); // Clean up empty bucket
                return true;
            }
        }
    }
    return false;
}

int main() {
    ifstream fin("lab-37-data-3.txt");
    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    // Hash table: Key = int (hash index), Value = list of strings (chained records)

    map<int, list<string>> hash_table;

    string code;

    while (fin >> code) {
        int index = gen_hash_index(code);
        // Insert the code into the list at that specific hash index
        hash_table[index].push_back(code);
    }
    fin.close();

    // Display the first 100 entries in the hash table
    int choice = 0;
    do {
        cout << "\n--- Hash Table Menu ---\n";
        cout << "1. Print first 100 entries\n";
        cout << "2. Search for a key\n";
        cout << "3. Add a key\n";
        cout << "4. Remove a key\n";
        cout << "5. Modify a key\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "\nDisplaying the first 100 map entries:\n";
                int count = 0;
                for (auto it = hash_table.begin(); it != hash_table.end() && count < 100; ++it) {
                    cout << "Index " << it->first << ": ";
                    for (const string& c : it->second) {
                        cout << c << " ";
                    }
                    cout << endl;
                    count++;
                }
                break;
            }

            case 2: {
                string key;
                cout << "Enter key to search: ";
                cin >> key;
                if (search_key(hash_table, key))
                    cout << "Key FOUND!\n";
                else
                    cout << "Key NOT FOUND!\n";
                break;
            }

            case 3: {
                string key;
                cout << "Enter key to add: ";
                cin >> key;
                add_key(hash_table, key);
                cout << "Key ADDED.\n";
                break;
            }

            case 4: {
                string key;
                cout << "Enter key to remove: ";
                cin >> key;
                if (remove_key(hash_table, key))
                    cout << "Key REMOVED.\n";
                else
                    cout << "Key NOT FOUND!\n";
                break;
            }

            case 5: {
                string oldKey, newKey;
                cout << "Enter key to modify: ";
                cin >> oldKey;
                if (remove_key(hash_table, oldKey)) {
                    cout << "Enter new key: ";
                    cin >> newKey;
                    add_key(hash_table, newKey);
                    cout << "Key MODIFIED.\n";
                } else {
                    cout << "Old key NOT FOUND. Cannot modify.\n";
                }
                break;
            }

            case 6: 
                cout << "Exiting...\n";
                break;
            default:
                cout << "Feature not yet implemented.\n";
        }
    } while (choice != 6);
    
    return 0;
}