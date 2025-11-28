#pragma once
#include <vector>
#include <memory>
#include "Client.h"
#include "Account.h"
#include "Transaction.h"

class Bank {
private:
    std::string bankName;
    std::vector<std::unique_ptr<Client>> clients;
    std::vector<std::unique_ptr<Account>> accounts;
    std::vector<std::unique_ptr<Transaction>> transactions;

    Client* findClientById(int clientId);
    Account* findAccountByNumber(const std::string& accountNumber);

public:
    Bank(std::string name);
    
    bool addClient(std::unique_ptr<Client> client);
    bool removeClient(int clientId);
    Client* searchClient(int clientId);
    void displayAllClients() const;
    bool updateClient(int clientId, const std::string& fname, const std::string& lname);
    
    bool openAccount(int clientId, AccountType type);
    bool closeAccount(const std::string& accountNumber);
    void displayClientAccounts(int clientId) const;
    Account* searchAccount(const std::string& accountNumber);
    
    bool depositMoney(const std::string& accountNumber, double amount);
    bool withdrawMoney(const std::string& accountNumber, double amount);
    bool transferMoney(const std::string& fromAccount, const std::string& toAccount, double amount);
    
    void displayBankInfo() const;
    void displayAllAccounts() const;
    void displayTransactionHistory() const;
    void displayStatistics() const;
};
