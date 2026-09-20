#include "MutualFundPosition.h"

void MutualFundPosition::addPosition(string fundName,MutualFundHolding position) {
    positions[fundName] = position;
}

void MutualFundPosition::removePosition(string fundName) {
    positions.erase(fundName);
}

MutualFundHolding* MutualFundPosition::getPosition(string fundName) {
    auto it = positions.find(fundName);
    if (it != positions.end()) {
        return &it->second;
    }
    return nullptr;
}