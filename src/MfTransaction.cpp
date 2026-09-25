#include "MfTransaction.h"

MutualFundTransaction::MutualFundTransaction(int transaction_id,string transaction_type,string timestamp,MutualFund mf,double units,double nav)
    : Transaction(transaction_id,transaction_type,units * nav,timestamp),mf(mf),units(units),nav(nav) {}

MutualFundTransaction::~MutualFundTransaction() {}

MutualFund MutualFundTransaction::getMutualFund() {
    return mf;
}

double MutualFundTransaction::getUnits() {
    return units;
}

double MutualFundTransaction::getNAV() {
    return nav;
}