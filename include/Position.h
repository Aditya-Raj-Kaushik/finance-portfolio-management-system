
#ifndef POSITION_H
#define POSITION_H

#include "Stock.h"

struct Position {
    Stock stk;
    double avg_buy_price;
    int qty;

    Position()
        : avg_buy_price(0.0), qty(0) {}

    Position(Stock stock, double avg_price, int quantity)
        : stk(stock),
          avg_buy_price(avg_price),
          qty(quantity) {}
};

#endif
