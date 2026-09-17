#include "Stock.h"
#include <cstring>

Stock::Stock() {
    symbol = nullptr;
    sector = "";
}

Stock::Stock(string name, char symbol[], string sector,Fundamentals fnd, Marketdata Md) {
    this->name = name;
    this->symbol = new char[strlen(symbol) + 1];
    strcpy(this->symbol, symbol);
    this->sector = sector;
    this->fnd = fnd;
    this->Md = Md;
}
//chutiya
Stock::~Stock() {
    delete[] symbol;
}

string Stock::getName() {
    return name;
}

char* Stock::getSymbol() {
    return symbol;
}

string Stock::getSector() {
    return sector;
}

Fundamentals Stock::getfnd() {
    return fnd;
}

Marketdata Stock::getMd() {
    return Md;
}