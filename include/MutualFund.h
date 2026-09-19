#ifndef MUTUALFUND_H
#define MUTUALFUND_H
#include<string>
#include "Returns.h"

using namespace std;

class MutualFund{
    protected:
        string mf_name;
        string type_of_fund;
        Returns r;
        int min_invst;
        long int fundSize;
        float nav;
    public:

};
#endif