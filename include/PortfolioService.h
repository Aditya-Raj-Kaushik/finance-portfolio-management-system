
#ifndef PORTFOLIO_SERVICE_H
#define PORTFOLIO_SERVICE_H

#include "Portfolio.h"
#include "MarketDataService.h"
#include "StockTransactions.h"

#include <vector>

class PortfolioService {
private:
    Portfolio portfolio;
    MarketDataService marketDataService;

    // Stores completed stock transactions
    std::vector<StockTransaction> transactions;

    int nextTransactionId;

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
