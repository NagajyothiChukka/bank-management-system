#include "../include/Bank.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>

using namespace std;

Bank::Bank() { loadData(); }
Bank::~Bank() { saveData(); }

int Bank::findAccountIndex(const string& accNum) {
    auto it = find_if(accounts.begin(), accounts.end(),[&](const Account& acc) {
        return acc.getAccountNumber() == accNum;
    });
    if(it != accounts.end()) return distance(accounts.begin(), it);
    return -1;
}

void Bank::createAccount() {
    string accNum, name, pass;
    double initialDeposit;

    cout << "\n--- Create new Account ---\n";
    cout << "Enter unique Account Number: ";
    cin >> accNum;

    if (findAccountIndex(accNum) != -1) {
        cout << "\n[Error] Account number already exists!\n";
        return;
    }

    cin.ignore();
    cout << "Enter Full name: ";
    getline(cin, name);
    cout << "Create Password: ";
    cin >> pass;
    cout << "Enter Initial Deposit Amount: $";
    cin >> initialDeposit;

    if (initialDeposit < 0) {
        cout << "\n[Error] Initial deposit cannot be negative.\n";
        return;
    }


    accounts.push_back(Account(accNum, name, pass, initialDeposit));
    cout << "\n[Success] Account created successfully!\n";
    saveData();
}

void Bank::userLogin() {
    string accNum, pass;
    cout << "\n--- User Login ---\n";
    cout << "Account Number: ";
    cin >> accNum;
    cout << "Password: ";
    cin >> pass;

    int idx = findAccountIndex(accNum);
    if(idx == -1 || !accounts[idx].authenticate(pass)) {
        cout << "\n[Error] Invalid credentials!\n";
        return;
    }

    int choice;
    do {
        cout << "\n=== Welcome, " << accounts[idx].getName() << " ===\n";
        cout << "1. Deposit Money\n2. Withdraw Money\n3. Check Balance\n4.Transaction History\n5. Logout\nChoice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                double amt; cout << "Amount: $"; cin >> amt;
                accounts[idx].deposit(amt); saveData(); break;
            }
            case 2: {
                double amt; cout << "Amount: $"; cin >> amt;
                if (accounts[idx].withdraw(amt)) saveData(); break;
            }
            case 3:
                cout << "\nBalance: $" << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
                break;
            case 4: accounts[idx].displayHistory(); break;
        }
    } while (choice != 5);
}

void Bank::saveData() const {
    ofstream outFile(FILE_NAME, ios::trunc);
    if (!outFile) return;
    for (const auto& acc : accounts) acc.saveToFile(outFile);
    outFile.close();
}

void Bank::loadData() {
    ifstream inFile(FILE_NAME);
    if (!inFile) return;
    accounts.clear();
    while (inFile.peek() != EOF) {
        Account acc;
        acc.loadFromFile(inFile);
        if (!acc.getAccountNumber().empty()) accounts.push_back(acc);
    }
    inFile.close();
}

