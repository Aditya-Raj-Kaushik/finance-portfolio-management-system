
#ifndef PORTFOLIO_SERVICE_H
#define PORTFOLIO_SERVICE_H

#include "Portfolio.h"
#include "MarketDataService.h"

class PortfolioService {
private:
    Portfolio portfolio;
    MarketDataService marketDataService;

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
    void searchStock();
};

#endif
