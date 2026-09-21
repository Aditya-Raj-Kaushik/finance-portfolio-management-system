#include "Cash.h"

Cash::Cash(){
    balance = 0.0;
}


Cash::Cash(double balance){
    this->balance = balance;
}


double Cash::getBalance(){
    return balance;
}


void Cash::deposit(double amount){
    if(amount > 0){
        balance += amount;
    }
}


bool Cash::withdraw(double amount){
    if(amount>0 && amount<=balance){
        balance-=amount;
        return true;
    }
    return false;
}