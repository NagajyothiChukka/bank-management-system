#include "../include/Account.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

Account::Account() : balance(0.0) {}

Account::Account(string accNum, string accName, string accPass, double initialDeposit) {
     accountNumber = accNum;
     name = accName;
     password = accPass;
     balance = initialDeposit;
     recordTransaction("Account created with initial deposit of $" + to_string(initialDeposit));
}

string Account::getAccountNumber() const { return accountNumber; }
string Account::getName() const { return name; }
double Account::getBalance() const { return balance; }

bool Account::authenticate(const string& pass) const { return password == pass; }

void Account::deposit(double amount) {
    if(amount > 0) {
        balance += amount;
        recordTransaction("Deposited: $" + to_string(amount));
        cout << "\n[Success] $" << amount <<" deposited successfully!\n";
    }else {
        cout << "\n[Error] Invalid deposit amount.\n";
    }
}

bool Account::withdraw(double amount) {
    if (amount > balance) {
        cout << "\n[Error] Insufficient balance!\n";
        return false;
    } else if (amount <= 0) {
        cout << "\n[Error] Invalid withdrawal amount.\n";
        return false;
    } else {
        balance -= amount;
        recordTransaction("Withdraw: $" + to_string(amount));
        cout << "\n[Success] $" << amount << " withdrawn successfully!";
        return true;
    }
}

void Account::recordTransaction(const string& details) {
    transactionHistory.push_back(details);
}

void Account::displayHistory() const {
    cout << "\n--- Transaction History for Account: " << accountNumber << " ---\n";
    if(transactionHistory.empty()) {
        cout << "No transaction recorded yet.\n";
        return;
    }
    for (const auto& txn : transactionHistory) {
        cout << "- " << txn << "\n";
    }
}

void Account::saveToFile(ofstream& outFile) const {
    outFile << accountNumber << "," << name << "," << password << "," << balance << ",";
    outFile << transactionHistory.size();
    for(const auto& txn : transactionHistory) {
        outFile << "," << txn;
    }
    outFile << "\n";
}

void Account::loadFromFile(ifstream& inFile) {
    string txnSizeStr, txn;
    getline(inFile, accountNumber, ',');
    getline(inFile, name, ',');
    getline(inFile, password, ',');
    inFile >> balance;
    inFile.ignore();

    getline(inFile, txnSizeStr, ',');
    int txnSize = stoi(txnSizeStr);

    transactionHistory.clear();
    for (int i = 0; i < txnSize; ++i) {
        if (i == txnSize - 1) {
            getline(inFile, txn, '\n');
        } else {
            getline(inFile, txn, ',');
        }
        transactionHistory.push_back(txn);
    }
}