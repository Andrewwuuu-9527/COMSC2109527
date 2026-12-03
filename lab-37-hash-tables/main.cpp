// COMSC-210 | Lab 37 | Andrew
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Function to calculate the sum of ASCII values of characters in a string
int sum_ascii(const string& str) {
    int sum = 0;
    for (char c : str) {
        sum += (int)c;  // Add the ASCII value of the character to the sum
    }
    return sum;
}

int main() {
    ifstream fin("lab-37-data-3.txt");
    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    long long grandTotal = 0;   // Variable to hold the grand total of ASCII sums
    string code;

    while (fin >> code) {
        grandTotal += sum_ascii(code);  // Add the ASCII sum of the current code to the grand total
    }
    fin.close();

    cout << "Grand total of all ASCII values: " << grandTotal << endl;  // Output the grand total
     
    return 0;
}