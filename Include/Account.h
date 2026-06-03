#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>

class Account {
    private:
    std::string accountNumber;
    std::string name;
    std::string password;
    double balance;
    std::vector<std::string> transactionHistory;

    public:
       Account();
       Account(std::string accNum, std::string accName, std::string accPass, double initialDeposit);

       std::string getAccountNumber() const;
       std::string getName() const;
       double getBalance() const;

       bool authenticate(const std::string& pass) const;
       void deposit(double amount);
       bool withdraw(double amount);
       void recordTransaction(const std::string& details);
       void displayHistory() const;

       void saveToFile(std::ofstream& outFile) const;
       void loadFromFile(std::ifstream& inFile);
};

 #endif