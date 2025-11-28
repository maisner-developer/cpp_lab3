#pragma once
#include <string>

struct Address {
    std::string street;
    std::string city;
    std::string postalCode;
    std::string country;
    
    Address() : street(""), city(""), postalCode(""), country("") {}
    Address(std::string s, std::string c, std::string p, std::string cnt)
        : street(s), city(c), postalCode(p), country(cnt) {}
};
