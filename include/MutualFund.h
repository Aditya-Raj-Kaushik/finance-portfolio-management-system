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
        MutualFund();
        MutualFund(string mf_name,string type_of_fund,float nav,long int fundSize,int min_invst,Returns r);
        ~MutualFund();
        string getMFName();
        string getToF();
        Returns getR();
        int getMinInv();
        long int getFS();
        float getNAV();

};
#endif