// COMSC-210 | Lab 37 | Andrew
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
    cout << "Displaying the first 100 map entries:" << endl;
    int count = 0;
    for (auto it = hash_table.begin(); it != hash_table.end() && count < 100; ++it) {
        cout << "Index " << it->first << ": ";
        for (const string& c : it->second) {
            cout << c << " ";
        }
        cout << endl;
        count++;
    }
    
    return 0;
}