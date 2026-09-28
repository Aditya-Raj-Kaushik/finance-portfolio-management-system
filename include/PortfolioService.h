#ifndef PORTFOLIO_SERVICE_H
#define PORTFOLIO_SERVICE_H

#include "Portfolio.h"

class PortfolioService {
private:
    Portfolio portfolio;

public:
    PortfolioService();

    void viewPortfolio();

    void depositCash();
    void withdrawCash();

    void buyStock();
    void sellStock();

    void buyMutualFund();
    void sellMutualFund();

    void viewTransactions();
};

#endif