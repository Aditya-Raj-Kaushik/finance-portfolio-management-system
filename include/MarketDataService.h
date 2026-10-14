
#ifndef MARKET_DATA_SERVICE_H
#define MARKET_DATA_SERVICE_H

#include <string>
#include "MarketData.h"

class MarketDataService {
public:
    MarketDataService();

    Marketdata getMarketData(const std::string& symbol);

    double getExchangeRate(
        const std::string& fromCurrency,
        const std::string& toCurrency
    );
};

#endif
