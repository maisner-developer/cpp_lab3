#include "../include/Client.h"
#include <iostream>
#include <ctime>

int Client::clientCounter = 0;

Client::Client() : clientId(++clientCounter), firstName(""), lastName("") {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    registrationDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

Client::Client(std::string fname, std::string lname, Address addr)
    : clientId(++clientCounter), firstName(fname), lastName(lname), address(addr) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    registrationDate = Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
}

Client::~Client() {}

void Client::displayInfo() const {
    std::cout << "ID клиента: " << clientId << std::endl;
    std::cout << "ФИО: " << getFullName() << std::endl;
    std::cout << "Адрес: " << address.street << ", " << address.city 
              << ", " << address.postalCode << ", " << address.country << std::endl;
    std::cout << "Дата регистрации: " << registrationDate.toString() << std::endl;
    std::cout << "Тип клиента: " << getClientType() << std::endl;
}

PremiumClient::PremiumClient() : Client(), premiumLevel(1), discountPercent(5.0) {}

PremiumClient::PremiumClient(std::string fname, std::string lname, Address addr, int level, double discount)
    : Client(fname, lname, addr), premiumLevel(level), discountPercent(discount) {}

void PremiumClient::displayInfo() const {
    Client::displayInfo();
    std::cout << "Премиум уровень: " << premiumLevel << std::endl;
    std::cout << "Скидка: " << discountPercent << "%" << std::endl;
}
