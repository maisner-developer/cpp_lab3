#pragma once
#include <string>
#include "Date.h"

enum class TransactionType {
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER
};

class Transaction {
private:
    int transactionId;
    std::string senderAccount;
    std::string receiverAccount;
    double amount;
    Date transactionDate;
    TransactionType type;
    static int transactionCounter;

public:
    Transaction();
    Transaction(std::string sender, std::string receiver, double amt, TransactionType tType);
    
    int getTransactionId() const { return transactionId; }
    std::string getSenderAccount() const { return senderAccount; }
    std::string getReceiverAccount() const { return receiverAccount; }
    double getAmount() const { return amount; }
    Date getTransactionDate() const { return transactionDate; }
    TransactionType getType() const { return type; }
    
    void displayInfo() const;
    std::string getTypeString() const;
    
    static int getTransactionCounter() { return transactionCounter; }
};
