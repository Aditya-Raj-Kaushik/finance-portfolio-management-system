
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

using namespace std;

class Transaction {

protected:

    int transaction_id;
    string transaction_type;
    double total_amt;
    string timestamp;

public:

    Transaction();
    Transaction(int transaction_id,string transaction_type,double total_amt,string timestamp);
    virtual ~Transaction();
    int getTransactionId();
    string getTransactionType();
    double getTotalAmount();
    string getTimestamp();

};

#endif