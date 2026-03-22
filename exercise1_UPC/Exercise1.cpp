/**
 * @file Exercise1_ssow11.cpp
 * @author Sounkarou Sow
 * @date 2026-03-22
 * @brief This program validates UPC-A barcodes using the check digit algorithm.
 */

#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Calculates the check digit for a UPC code
 * @param upc The 11-digit UPC (without the check digit)
 * @return The calculated check digit
 */
int calculateCheckDigit(string upc) {
    int oddSum = 0;
    int evenSum = 0;

    for (int i = 0; i < 11; i++) {
        int digit = upc[i] - '0';

        if (i % 2 == 0) { // odd position (0-based index)
            oddSum += digit;
        }
        else {
            evenSum += digit;
        }
    }

    int total = (oddSum * 3) + evenSum;
    int mod = total % 10;

    if (mod == 0) {
        return 0;
    }
    else {
        return 10 - mod;
    }
}

/**
 * @brief Checks if a UPC is valid
 * @param upc The full 12-digit UPC
 * @return true if valid, false otherwise
 */
bool isValidUPC(string upc) {
    string first11 = upc.substr(0, 11);
    int givenCheckDigit = upc[11] - '0';

    int calculated = calculateCheckDigit(first11);

    return calculated == givenCheckDigit;
}

/**
 * @brief Ensures the UPC is 12 digits and numeric
 * @param upc The UPC input
 * @return true if valid format
 */
bool isValidFormat(string upc) {
    if (upc.length() != 12) return false;

    for (char c : upc) {
        if (!isdigit(c)) return false;
    }

    return true;
}

int main() {
    string upc;
    char choice;

    do {
        cout << "Enter a 12-digit UPC code: ";
        cin >> upc;

        if (!isValidFormat(upc)) {
            cout << "Invalid format. Please enter exactly 12 digits.\n";
        }
        else {
            if (isValidUPC(upc)) {
                cout << "UPC is VALID.\n";
            }
            else {
                cout << "UPC is INVALID.\n";
            }
        }

        cout << "Do you want to test another UPC? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    cout << "Program ended.\n";
    return 0;
}