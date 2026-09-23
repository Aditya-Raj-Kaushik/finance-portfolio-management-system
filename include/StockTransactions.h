#ifndef STOCK_TRANSACTION_H
#define STOCK_TRANSACTION_H

#include "Transaction.h"
#include "Stock.h"

class StockTransaction : public Transaction {

protected:

    Stock stk;
    int shares;
    double execution_price;

public:

    StockTransaction();
    StockTransaction(int transaction_id,string transaction_type,string timestamp,Stock stk,int shares,double execution_price);
    ~StockTransaction() override;
    Stock getStock();
    int getShares();
    double getExecutionPrice();

};

#endif