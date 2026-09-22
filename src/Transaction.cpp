#include "Transaction.h"

Transaction::Transaction(){
    transaction_id=0;
    transaction_type="";
    total_amt=0;
    timestamp="";
}

Transaction::Transaction(int transaction_id,string transaction_type,double total_amt,string timestamp){
    this->transaction_id=transaction_id;
    this->transaction_type=transaction_type;
    this->total_amt=total_amt;
    this->timestamp=timestamp;
}

Transaction::~Transaction(){}