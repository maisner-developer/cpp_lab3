#include "../include/Account.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

int Account::accountCounter = 0;

Account::Account() : accountNumber(""), ownerId(0), balance(0.0), type(AccountType::CHECKING), isActive(true) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    openDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

Account::Account(int owner, AccountType accType)
    : ownerId(owner), balance(0.0), type(accType), isActive(true) {
    accountNumber = generateAccountNumber();
    time_t now = time(0);
    tm* ltm = localtime(&now);
    openDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

std::string Account::generateAccountNumber() {
    accountCounter++;
    std::stringstream ss;
    ss << "ACC" << std::setfill('0') << std::setw(8) << accountCounter;
    return ss.str();
}

bool Account::deposit(double amount) {
    if (!isActive || amount <= 0) {
        return false;
    }
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (!isActive || amount <= 0 || balance < amount) {
        return false;
    }
    balance -= amount;
    return true;
}

bool Account::transfer(Account& toAccount, double amount) {
    if (!isActive || !toAccount.isActive || amount <= 0 || balance < amount) {
        return false;
    }
    balance -= amount;
    toAccount.balance += amount;
    return true;
}

std::string Account::getTypeString() const {
    return (type == AccountType::CHECKING) ? "Расчетный" : "Сберегательный";
}

void Account::displayInfo() const {
    std::cout << "Номер счета: " << accountNumber << std::endl;
    std::cout << "ID владельца: " << ownerId << std::endl;
    std::cout << "Тип счета: " << getTypeString() << std::endl;
    std::cout << "Баланс: " << std::fixed << std::setprecision(2) << balance << " руб." << std::endl;
    std::cout << "Дата открытия: " << openDate.toString() << std::endl;
    std::cout << "Статус: " << (isActive ? "Активный" : "Закрытый") << std::endl;
}
