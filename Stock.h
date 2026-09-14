#ifndef STOCK_H
#define STOCK_H
#include "Returns.h"
#include<string>
#include "Fundamentals.h"
#include "MarketData.h"

using namespace std;

class Stock{
    protected:
        string name;
        char symbol[5];//should use a pointer
        string sector;
        Fundamentals fnd;
        Marketdata Md;

    public:
        Stock();
        Stock(string name,char symbol[],string sector,Fundamentals fnd,Marketdata Md);
        ~Stock();
        string getName();
        char getSymbol();
        float getPrice();
        string getSector();
        Fundamentals getfnd();
        Marketdata getMd();

};
#endif