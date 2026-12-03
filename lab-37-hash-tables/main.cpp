// COMSC-210 | Lab 37 | Andrew
#include <iostream>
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
    // Test the sum_ascii function with a sample string
    string testStr = "ABC";
    cout << "Testing sum_ascii with 'ABC': " << sum_ascii(testStr) << endl;  // Expected output: 198 (65 + 66 + 67)
     
    return 0;
}