#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include "Cash.h"
#include "StockPosition.h"
#include "MutualFundPosition.h"

class Portfolio {
protected:
    Cash cash;
    StockPosition stockPositions;
    MutualFundPosition mutualFundPositions;

public:
    Portfolio();
    Portfolio(double initialBalance);
    ~Portfolio();

    double getBalance();

    void deposit(double amount);
    bool withdraw(double amount);

    StockPosition& getStockPositions();
    MutualFundPosition& getMutualFundPositions();
};

#endif