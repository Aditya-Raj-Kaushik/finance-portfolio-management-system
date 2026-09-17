#include "MarketData.h"

Marketdata::Marketdata(){
    price = 0;
    volume = 0;
}


Marketdata::Marketdata( float price,long int volume){
    this->price = price;
    this->volume = volume;
}


Marketdata::~Marketdata(){}


float Marketdata::getPrice(){
    return price;
}


long int Marketdata::getVolume(){
    return volume;
}
