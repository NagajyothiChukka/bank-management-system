#include <iostream>
#include "../include/Bank.h"

using namespace std;

int main() {
    Bank globalBank;
    int mainChoice;

    do {
        cout << "\n====================================\n";
        cout << "      BANK MANAGEMENT SYSTEM        \n";
        cout << "====================================\n";
        cout << "1. Open a New Account\n";
        cout << "2. Login to Existing Account\n";
        cout << "3. Exit Application\n";
        cout << "Select option (1-3): ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1: globalBank.createAccount(); break;
            case 2: globalBank.userLogin(); break;
            case 3: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice.\n";
        }
    } while (mainChoice != 3);

    return 0;
}