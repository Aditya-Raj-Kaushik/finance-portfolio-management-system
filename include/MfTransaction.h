#ifndef MFTRANSACTION_H
#define MFTRANSACTION_H

#include <string>
#include "Transaction.h"
#include "MutualFund.h"

using namespace std;

class MutualFundTransaction : public Transaction {
protected:
    MutualFund mf;
    double units;
    double nav;

public:
    MutualFundTransaction(
        int transaction_id,
        string transaction_type,
        string timestamp,
        MutualFund mf,
        double units,
        double nav
    );

    ~MutualFundTransaction() override;

    MutualFund getMutualFund();
    double getUnits();
    double getNAV();
};

#endif