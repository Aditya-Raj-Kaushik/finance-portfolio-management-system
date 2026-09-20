#ifndef POSITION_H
#define POSITION_H

#include "Stock.h"

struct Position {

    Stock stk;
    float avg_buy_price;
    int qty;

    Position()
        : avg_buy_price(0.0f), qty(0) {}

    Position(Stock stock, float avg_price, int quantity)
        : stk(stock),
          avg_buy_price(avg_price),
          qty(quantity) {}

};

#endif