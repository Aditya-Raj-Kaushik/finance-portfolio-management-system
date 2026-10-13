#ifndef MARKET_DATA_SERVICE_H
#define MARKET_DATA_SERVICE_H

#include <string>
#include "MarketData.h"

using namespace std;

class MarketDataService {
public:
    MarketDataService();

    Marketdata getMarketData(const string& symbol);
};

#endif
