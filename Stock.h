#ifndef STOCK_H
#define STOCK_H
#include "Returns.h"
#include<string>
#include "Fundamentals.h"
using namespace std;

class Stock{
    protected:
        string name;
        char symbol[5];
        float price;
        string sector;
        Fundamentals fnd;

    public:
        Stock();
        Stock(string name,char symbol[],float price,string sector,Fundamentals fnd);
        ~Stock();
        string getName();
        char getSymbol();
        float getPrice();
        string getSector();
        Fundamentals getfnd();

};
#endif