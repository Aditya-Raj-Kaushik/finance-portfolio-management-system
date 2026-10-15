#ifndef STOCK_POSITION_H
#define STOCK_POSITION_H

#include <unordered_map>
#include <string>
#include "Position.h"

using namespace std;

class StockPosition {

protected:

    unordered_map<string, Position> positions;

public:
    void addPosition(string symbol, Position position);
    void removePosition(string symbol);
    Position* getPosition(string symbol);
    
const unordered_map<string, Position>& getAllPositions() const;


};

#endif