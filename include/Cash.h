#ifndef CASH_H
#define CASH_H

class Cash {

protected:

    double balance;

public:

    Cash();

    Cash(double balance);

    double getBalance();

    void deposit(double amount);

    bool withdraw(double amount);

};

#endif