
#include "MarketData.h"

Marketdata::Marketdata()
    : price(0), volume(0), currency("") {
}

Marketdata::Marketdata(
    float price,
    long int volume,
    const std::string& currency
) : price(price), volume(volume), currency(currency) {
}

Marketdata::~Marketdata() {
}

float Marketdata::getPrice() {
    return price;
}

long int Marketdata::getVolume() {
    return volume;
}

std::string Marketdata::getCurrency() {
    return currency;
}
