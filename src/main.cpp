#define NOMINMAX
#include <iostream>
#include <windows.h>
#include <limits>
#include <io.h>
#include <fcntl.h>
#include "../include/Bank.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n========================================" << endl;
    cout << "     БАНКОВСКАЯ СИСТЕМА" << endl;
    cout << "========================================" << endl;
    cout << "1. Управление клиентами" << endl;
    cout << "2. Управление счетами" << endl;
    cout << "3. Банковские операции" << endl;
    cout << "4. Отчеты и аналитика" << endl;
    cout << "0. Выход" << endl;
    cout << "========================================" << endl;
    cout << "Выберите пункт меню: ";
}

void clientMenu(Bank& bank) {
    while (true) {
        cout << "\n--- Управление клиентами ---" << endl;
        cout << "1. Добавить клиента" << endl;
        cout << "2. Добавить премиум-клиента" << endl;
        cout << "3. Удалить клиента" << endl;
        cout << "4. Найти клиента" << endl;
        cout << "5. Показать всех клиентов" << endl;
        cout << "6. Редактировать клиента" << endl;
        cout << "0. Назад" << endl;
        cout << "Выбор: ";
        
        int choice;
        cin >> choice;
        clearInput();
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                string fname, lname, street, city, postal, country;
                cout << "Имя: ";
                getline(cin, fname);
                cout << "Фамилия: ";
                getline(cin, lname);
                cout << "Улица: ";
                getline(cin, street);
                cout << "Город: ";
                getline(cin, city);
                cout << "Индекс: ";
                getline(cin, postal);
                cout << "Страна: ";
                getline(cin, country);
                
                Address addr(street, city, postal, country);
                auto client = make_unique<Client>(fname, lname, addr);
                bank.addClient(move(client));
                break;
            }
            case 2: {
                string fname, lname, street, city, postal, country;
                int level;
                double discount;
                
                cout << "Имя: ";
                getline(cin, fname);
                cout << "Фамилия: ";
                getline(cin, lname);
                cout << "Улица: ";
                getline(cin, street);
                cout << "Город: ";
                getline(cin, city);
                cout << "Индекс: ";
                getline(cin, postal);
                cout << "Страна: ";
                getline(cin, country);
                cout << "Премиум уровень (1-5): ";
                cin >> level;
                cout << "Скидка (%): ";
                cin >> discount;
                clearInput();
                
                Address addr(street, city, postal, country);
                auto client = make_unique<PremiumClient>(fname, lname, addr, level, discount);
                bank.addClient(move(client));
                break;
            }
            case 3: {
                int id;
                cout << "ID клиента для удаления: ";
                cin >> id;
                clearInput();
                bank.removeClient(id);
                break;
            }
            case 4: {
                int id;
                cout << "ID клиента: ";
                cin >> id;
                clearInput();
                
                Client* client = bank.searchClient(id);
                if (client) {
                    cout << "\nКлиент найден:" << endl;
                    client->displayInfo();
                } else {
                    cout << "Клиент не найден." << endl;
                }
                break;
            }
            case 5:
                bank.displayAllClients();
                break;
            case 6: {
                int id;
                string fname, lname;
                cout << "ID клиента: ";
                cin >> id;
                clearInput();
                cout << "Новое имя: ";
                getline(cin, fname);
                cout << "Новая фамилия: ";
                getline(cin, lname);
                bank.updateClient(id, fname, lname);
                break;
            }
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
}

void accountMenu(Bank& bank) {
    while (true) {
        cout << "\n--- Управление счетами ---" << endl;
        cout << "1. Открыть расчетный счет" << endl;
        cout << "2. Открыть сберегательный счет" << endl;
        cout << "3. Закрыть счет" << endl;
        cout << "4. Показать счета клиента" << endl;
        cout << "5. Найти счет" << endl;
        cout << "6. Показать все счета" << endl;
        cout << "0. Назад" << endl;
        cout << "Выбор: ";
        
        int choice;
        cin >> choice;
        clearInput();
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                int clientId;
                cout << "ID клиента: ";
                cin >> clientId;
                clearInput();
                bank.openAccount(clientId, AccountType::CHECKING);
                break;
            }
            case 2: {
                int clientId;
                cout << "ID клиента: ";
                cin >> clientId;
                clearInput();
                bank.openAccount(clientId, AccountType::SAVINGS);
                break;
            }
            case 3: {
                string accNum;
                cout << "Номер счета: ";
                getline(cin, accNum);
                bank.closeAccount(accNum);
                break;
            }
            case 4: {
                int clientId;
                cout << "ID клиента: ";
                cin >> clientId;
                clearInput();
                bank.displayClientAccounts(clientId);
                break;
            }
            case 5: {
                string accNum;
                cout << "Номер счета: ";
                getline(cin, accNum);
                
                Account* account = bank.searchAccount(accNum);
                if (account) {
                    cout << "\nСчет найден:" << endl;
                    account->displayInfo();
                } else {
                    cout << "Счет не найден." << endl;
                }
                break;
            }
            case 6:
                bank.displayAllAccounts();
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
}

void operationMenu(Bank& bank) {
    while (true) {
        cout << "\n--- Банковские операции ---" << endl;
        cout << "1. Пополнить счет" << endl;
        cout << "2. Снять деньги" << endl;
        cout << "3. Перевести деньги" << endl;
        cout << "0. Назад" << endl;
        cout << "Выбор: ";
        
        int choice;
        cin >> choice;
        clearInput();
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                string accNum;
                double amount;
                cout << "Номер счета: ";
                getline(cin, accNum);
                cout << "Сумма: ";
                cin >> amount;
                clearInput();
                bank.depositMoney(accNum, amount);
                break;
            }
            case 2: {
                string accNum;
                double amount;
                cout << "Номер счета: ";
                getline(cin, accNum);
                cout << "Сумма: ";
                cin >> amount;
                clearInput();
                bank.withdrawMoney(accNum, amount);
                break;
            }
            case 3: {
                string fromAcc, toAcc;
                double amount;
                cout << "Счет отправителя: ";
                getline(cin, fromAcc);
                cout << "Счет получателя: ";
                getline(cin, toAcc);
                cout << "Сумма: ";
                cin >> amount;
                clearInput();
                bank.transferMoney(fromAcc, toAcc, amount);
                break;
            }
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
}

void reportMenu(Bank& bank) {
    while (true) {
        cout << "\n--- Отчеты и аналитика ---" << endl;
        cout << "1. Информация о банке" << endl;
        cout << "2. Список клиентов" << endl;
        cout << "3. Список счетов" << endl;
        cout << "4. История транзакций" << endl;
        cout << "5. Статистика" << endl;
        cout << "0. Назад" << endl;
        cout << "Выбор: ";
        
        int choice;
        cin >> choice;
        clearInput();
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1:
                bank.displayBankInfo();
                break;
            case 2:
                bank.displayAllClients();
                break;
            case 3:
                bank.displayAllAccounts();
                break;
            case 4:
                bank.displayTransactionHistory();
                break;
            case 5:
                bank.displayStatistics();
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    
    Bank bank("Центральный Банк");
    
    while (true) {
        showMenu();
        int choice;
        cin >> choice;
        clearInput();
        
        switch (choice) {
            case 1:
                clientMenu(bank);
                break;
            case 2:
                accountMenu(bank);
                break;
            case 3:
                operationMenu(bank);
                break;
            case 4:
                reportMenu(bank);
                break;
            case 0:
                cout << "\nСпасибо за использование банковской системы!" << endl;
                return 0;
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
    
    return 0;
}