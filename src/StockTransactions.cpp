#include "StockTransactions.h"

StockTransaction::StockTransaction(): Transaction() {
    shares = 0;
    execution_price = 0.0;

}

StockTransaction::StockTransaction(int transaction_id,string transaction_type,string timestamp,Stock stk,int shares,double execution_price)
    : Transaction(transaction_id,transaction_type,shares * execution_price,timestamp) {
    this->stk = stk;
    this->shares = shares;
    this->execution_price = execution_price;

}

StockTransaction::~StockTransaction() {}


Stock StockTransaction::getStock() {
    return stk;
}


int StockTransaction::getShares() {
    return shares;
}


double StockTransaction::getExecutionPrice() {
    return execution_price;
}