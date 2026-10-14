
#ifndef MARKETDATA_H
#define MARKETDATA_H

#include <string>

class Marketdata {
protected:
    float price;
    long int volume;
    std::string currency;

public:
    Marketdata();
    Marketdata(float price, long int volume,
               const std::string& currency = "USD");
    ~Marketdata();

    float getPrice();
    long int getVolume();
    std::string getCurrency();
};

#endif
