#include "../include/Bank.h"
#include <iostream>
#include <algorithm>

Bank::Bank(std::string name) : bankName(name) {}

Client* Bank::findClientById(int clientId) {
    for (auto& client : clients) {
        if (client->getClientId() == clientId) {
            return client.get();
        }
    }
    return nullptr;
}

Account* Bank::findAccountByNumber(const std::string& accountNumber) {
    for (auto& account : accounts) {
        if (account->getAccountNumber() == accountNumber) {
            return account.get();
        }
    }
    return nullptr;
}

bool Bank::addClient(std::unique_ptr<Client> client) {
    if (!client) return false;
    clients.push_back(std::move(client));
    std::cout << "Клиент успешно добавлен!" << std::endl;
    return true;
}

bool Bank::removeClient(int clientId) {
    bool hasAccounts = false;
    for (const auto& account : accounts) {
        if (account->getOwnerId() == clientId && account->getIsActive()) {
            hasAccounts = true;
            break;
        }
    }
    
    if (hasAccounts) {
        std::cout << "Ошибка: У клиента есть активные счета. Удаление невозможно." << std::endl;
        return false;
    }
    
    auto it = std::remove_if(clients.begin(), clients.end(),
        [clientId](const std::unique_ptr<Client>& c) { return c->getClientId() == clientId; });
    
    if (it != clients.end()) {
        clients.erase(it, clients.end());
        std::cout << "Клиент успешно удален!" << std::endl;
        return true;
    }
    
    std::cout << "Ошибка: Клиент не найден." << std::endl;
    return false;
}

Client* Bank::searchClient(int clientId) {
    return findClientById(clientId);
}

void Bank::displayAllClients() const {
    if (clients.empty()) {
        std::cout << "Нет зарегистрированных клиентов." << std::endl;
        return;
    }
    
    std::cout << "\n=== Список всех клиентов ===" << std::endl;
    for (const auto& client : clients) {
        std::cout << "\n";
        client->displayInfo();
        std::cout << "-------------------" << std::endl;
    }
}

bool Bank::updateClient(int clientId, const std::string& fname, const std::string& lname) {
    Client* client = findClientById(clientId);
    if (!client) {
        std::cout << "Ошибка: Клиент не найден." << std::endl;
        return false;
    }
    
    client->setFirstName(fname);
    client->setLastName(lname);
    std::cout << "Данные клиента обновлены!" << std::endl;
    return true;
}

bool Bank::openAccount(int clientId, AccountType type) {
    if (!findClientById(clientId)) {
        std::cout << "Ошибка: Клиент не найден." << std::endl;
        return false;
    }
    
    auto account = std::make_unique<Account>(clientId, type);
    std::cout << "Счет успешно открыт! Номер: " << account->getAccountNumber() << std::endl;
    accounts.push_back(std::move(account));
    return true;
}

bool Bank::closeAccount(const std::string& accountNumber) {
    Account* account = findAccountByNumber(accountNumber);
    if (!account) {
        std::cout << "Ошибка: Счет не найден." << std::endl;
        return false;
    }
    
    if (account->getBalance() != 0) {
        std::cout << "Ошибка: Баланс счета не равен нулю. Закрытие невозможно." << std::endl;
        return false;
    }
    
    account->deactivate();
    std::cout << "Счет успешно закрыт!" << std::endl;
    return true;
}

void Bank::displayClientAccounts(int clientId) const {
    bool found = false;
    std::cout << "\n=== Счета клиента ID " << clientId << " ===" << std::endl;
    
    for (const auto& account : accounts) {
        if (account->getOwnerId() == clientId) {
            std::cout << "\n";
            account->displayInfo();
            std::cout << "-------------------" << std::endl;
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "У клиента нет счетов." << std::endl;
    }
}

Account* Bank::searchAccount(const std::string& accountNumber) {
    return findAccountByNumber(accountNumber);
}

bool Bank::depositMoney(const std::string& accountNumber, double amount) {
    Account* account = findAccountByNumber(accountNumber);
    if (!account) {
        std::cout << "Ошибка: Счет не найден." << std::endl;
        return false;
    }
    
    if (account->deposit(amount)) {
        auto transaction = std::make_unique<Transaction>("", accountNumber, amount, TransactionType::DEPOSIT);
        transactions.push_back(std::move(transaction));
        std::cout << "Пополнение выполнено успешно!" << std::endl;
        return true;
    }
    
    std::cout << "Ошибка: Не удалось выполнить пополнение." << std::endl;
    return false;
}

bool Bank::withdrawMoney(const std::string& accountNumber, double amount) {
    Account* account = findAccountByNumber(accountNumber);
    if (!account) {
        std::cout << "Ошибка: Счет не найден." << std::endl;
        return false;
    }
    
    if (account->withdraw(amount)) {
        auto transaction = std::make_unique<Transaction>(accountNumber, "", amount, TransactionType::WITHDRAWAL);
        transactions.push_back(std::move(transaction));
        std::cout << "Снятие выполнено успешно!" << std::endl;
        return true;
    }
    
    std::cout << "Ошибка: Недостаточно средств или счет неактивен." << std::endl;
    return false;
}

bool Bank::transferMoney(const std::string& fromAccount, const std::string& toAccount, double amount) {
    Account* from = findAccountByNumber(fromAccount);
    Account* to = findAccountByNumber(toAccount);
    
    if (!from || !to) {
        std::cout << "Ошибка: Один из счетов не найден." << std::endl;
        return false;
    }
    
    if (from->transfer(*to, amount)) {
        auto transaction = std::make_unique<Transaction>(fromAccount, toAccount, amount, TransactionType::TRANSFER);
        transactions.push_back(std::move(transaction));
        std::cout << "Перевод выполнен успешно!" << std::endl;
        return true;
    }
    
    std::cout << "Ошибка: Не удалось выполнить перевод." << std::endl;
    return false;
}

void Bank::displayBankInfo() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "         " << bankName << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Всего клиентов: " << clients.size() << std::endl;
    std::cout << "Всего счетов: " << accounts.size() << std::endl;
    std::cout << "Всего транзакций: " << transactions.size() << std::endl;
}

void Bank::displayAllAccounts() const {
    if (accounts.empty()) {
        std::cout << "Нет открытых счетов." << std::endl;
        return;
    }
    
    std::cout << "\n=== Список всех счетов ===" << std::endl;
    for (const auto& account : accounts) {
        std::cout << "\n";
        account->displayInfo();
        std::cout << "-------------------" << std::endl;
    }
}

void Bank::displayTransactionHistory() const {
    if (transactions.empty()) {
        std::cout << "Нет записей о транзакциях." << std::endl;
        return;
    }
    
    std::cout << "\n=== История транзакций ===" << std::endl;
    for (const auto& transaction : transactions) {
        std::cout << "\n";
        transaction->displayInfo();
        std::cout << "-------------------" << std::endl;
    }
}

void Bank::displayStatistics() const {
    int activeAccounts = 0;
    for (const auto& account : accounts) {
        if (account->getIsActive()) {
            activeAccounts++;
        }
    }
    
    std::cout << "\n=== Статистика ===" << std::endl;
    std::cout << "Всего клиентов: " << clients.size() << std::endl;
    std::cout << "Всего счетов: " << accounts.size() << std::endl;
    std::cout << "Активных счетов: " << activeAccounts << std::endl;
    std::cout << "Закрытых счетов: " << (accounts.size() - activeAccounts) << std::endl;
    std::cout << "Всего транзакций: " << transactions.size() << std::endl;
}
