#ifndef MARKET_DATA_SERVICE_H
#define MARKET_DATA_SERVICE_H

#include <string>
#include "MarketData.h"

class MarketDataService {
public:
    MarketDataService();
    Marketdata getMarketData(const std::string& symbol);
};

#endif
