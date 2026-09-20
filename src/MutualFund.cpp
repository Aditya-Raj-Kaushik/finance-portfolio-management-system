#include "MutualFund.h"

MutualFund::MutualFund(){
    mf_name = "";
    type_of_fund = "";
    min_invst = 0;
    fundSize = 0;
    nav = 0.0;
}


MutualFund::MutualFund(string mf_name,string type_of_fund,float nav,long int fundSize,int min_invst,Returns r){
    this->mf_name = mf_name;
    this->type_of_fund = type_of_fund;
    this->min_invst = min_invst;
    this->fundSize = fundSize;
    this->nav = nav;
    this->r = r;
}


MutualFund::~MutualFund(){}


string MutualFund::getMFName(){
    return mf_name;
}


string MutualFund::getToF(){
    return type_of_fund;
}


Returns MutualFund::getR(){
    return r;
}


int MutualFund::getMinInv(){
    return min_invst;
}


long int MutualFund::getFS(){
    return fundSize;
}


float MutualFund::getNAV(){
    return nav;
}