#ifndef BANK_H
#define BANK_H

#include <vector>
#include <string>
#include "Account.h"

class Bank {
    private:
       std::vector<Account> accounts;
       const std::string FILE_NAME = "bank_data.txt";
       int findAccountIndex(const std::string& accNum);

       public:
          Bank();
          ~Bank();

          void createAccount();
          void userLogin();
          void saveData() const;
          void loadData();
};
  #endif