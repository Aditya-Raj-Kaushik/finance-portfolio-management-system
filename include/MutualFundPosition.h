#ifndef MUTUAL_FUND_POSITION_H
#define MUTUAL_FUND_POSITION_H
#include <unordered_map>
#include <string>
#include "MutualFund.h"

using namespace std;

struct MutualFundHolding {

    MutualFund mf;
    float avg_buy_nav;
    float units;

    MutualFundHolding()
        : avg_buy_nav(0.0f), units(0.0f) {}

    MutualFundHolding(
        MutualFund fund,
        float avg_nav,
        float quantity
    )
        : mf(fund),
          avg_buy_nav(avg_nav),
          units(quantity) {}

};


class MutualFundPosition{
    protected:
        unordered_map<string,MutualFundHolding>positions;
    public:
        void addPosition(string fundName,MutualFundHolding position);

        void removePosition(string fundName);

        MutualFundHolding* getPosition(string fundName);
};

#endif