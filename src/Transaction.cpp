#include "../include/Transaction.h"
#include <iostream>
#include <iomanip>
#include <ctime>

int Transaction::transactionCounter = 0;

Transaction::Transaction() : transactionId(++transactionCounter), amount(0.0), type(TransactionType::DEPOSIT) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    transactionDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

Transaction::Transaction(std::string sender, std::string receiver, double amt, TransactionType tType)
    : transactionId(++transactionCounter), senderAccount(sender), receiverAccount(receiver), 
      amount(amt), type(tType) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    transactionDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

std::string Transaction::getTypeString() const {
    switch (type) {
        case TransactionType::DEPOSIT: return "Пополнение";
        case TransactionType::WITHDRAWAL: return "Снятие";
        case TransactionType::TRANSFER: return "Перевод";
        default: return "Неизвестно";
    }
}

void Transaction::displayInfo() const {
    std::cout << "ID транзакции: " << transactionId << std::endl;
    std::cout << "Тип: " << getTypeString() << std::endl;
    std::cout << "Счет отправителя: " << (senderAccount.empty() ? "N/A" : senderAccount) << std::endl;
    std::cout << "Счет получателя: " << (receiverAccount.empty() ? "N/A" : receiverAccount) << std::endl;
    std::cout << "Сумма: " << std::fixed << std::setprecision(2) << amount << " руб." << std::endl;
    std::cout << "Дата: " << transactionDate.toString() << std::endl;
}
