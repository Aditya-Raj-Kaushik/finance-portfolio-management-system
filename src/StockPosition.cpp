#include "StockPosition.h"

void StockPosition::addPosition(string symbol, Position position) {
    positions[symbol] = position;
}

void StockPosition::removePosition(string symbol) {
   positions.erase(symbol);
}

Position* StockPosition::getPosition(string symbol) {
    auto it = positions.find(symbol);
    if (it != positions.end()) {
        return &it->second;
    }
    return nullptr;

}


const unordered_map<string, Position>&
StockPosition::getAllPositions() const {
    return positions;
}
