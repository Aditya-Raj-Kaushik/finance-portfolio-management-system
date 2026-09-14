#include "Stock.h"
#include <cstring>

Stock::Stock(){
    symbol[0] = '\0';
    sector="";
}

Stock::Stock(string name,char symbol[],string sector,Fundamentals fnd,Marketdata Md){
    this->name = name;
    strcpy(this->symbol, symbol);
    this->sector=sector;
    this->fnd = fnd;
    this->Md = Md;
}

Stock::~Stock(){}


string Stock::getName(){
    return name;
}


char Stock::getSymbol(){
    return symbol[0];//Needs to be fixed possible bug
}


string Stock::getSector(){
    return sector;
}


Fundamentals Stock::getfnd(){
    return fnd;
}


Marketdata Stock::getMd(){
    return Md;
}

