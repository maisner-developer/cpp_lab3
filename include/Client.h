#pragma once
#include <string>
#include "Address.h"
#include "Date.h"

class Client {
protected:
    int clientId;
    std::string firstName;
    std::string lastName;
    Address address;
    Date registrationDate;
    static int clientCounter;

public:
    Client();
    Client(std::string fname, std::string lname, Address addr);
    virtual ~Client();
    
    int getClientId() const { return clientId; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getFullName() const { return firstName + " " + lastName; }
    Address getAddress() const { return address; }
    Date getRegistrationDate() const { return registrationDate; }
    
    void setFirstName(const std::string& fname) { firstName = fname; }
    void setLastName(const std::string& lname) { lastName = lname; }
    void setAddress(const Address& addr) { address = addr; }
    
    virtual void displayInfo() const;
    virtual std::string getClientType() const { return "Обычный"; }
    
    static int getClientCounter() { return clientCounter; }
};

class PremiumClient : public Client {
private:
    int premiumLevel;
    double discountPercent;

public:
    PremiumClient();
    PremiumClient(std::string fname, std::string lname, Address addr, int level, double discount);
    
    int getPremiumLevel() const { return premiumLevel; }
    double getDiscountPercent() const { return discountPercent; }
    
    void setPremiumLevel(int level) { premiumLevel = level; }
    void setDiscountPercent(double discount) { discountPercent = discount; }
    
    void displayInfo() const override;
    std::string getClientType() const override { return "Премиум"; }
};
