#pragma once
#include <string>
#include "Date.h"

enum class AccountType {
    CHECKING,
    SAVINGS
};

class Account {
private:
    std::string accountNumber;
    int ownerId;
    double balance;
    AccountType type;
    Date openDate;
    bool isActive;
    static int accountCounter;

public:
    Account();
    Account(int owner, AccountType accType);
    
    std::string getAccountNumber() const { return accountNumber; }
    int getOwnerId() const { return ownerId; }
    double getBalance() const { return balance; }
    AccountType getType() const { return type; }
    Date getOpenDate() const { return openDate; }
    bool getIsActive() const { return isActive; }
    
    bool deposit(double amount);
    bool withdraw(double amount);
    bool transfer(Account& toAccount, double amount);
    
    void activate() { isActive = true; }
    void deactivate() { isActive = false; }
    
    void displayInfo() const;
    std::string getTypeString() const;
    
    static std::string generateAccountNumber();
    static int getAccountCounter() { return accountCounter; }
};
