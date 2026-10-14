#include "MarketDataService.h"
#include <iostream>
#include <exception>

int main() {
    try {
        MarketDataService service;
        Marketdata data = service.getMarketData("AAPL");

        std::cout << "Market Data Test Successful!\n";
        std::cout << "Symbol: AAPL\n";
        std::cout << "Price: $" << data.getPrice() << '\n';
        std::cout << "Volume: " << data.getVolume() << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
