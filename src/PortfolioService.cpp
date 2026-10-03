#include "PortfolioService.h"
#include <iostream>

using namespace std;


PortfolioService::PortfolioService():portfolio(50000.0){}


void PortfolioService::viewPortfolio(){
    cout << "\n========== PORTFOLIO ==========\n";
    cout << "Cash Balance: ₹"<< portfolio.getBalance() << endl;
    cout << "===============================\n";
}



void PortfolioService::depositCash(){
    double amt;
    cout << "\nEnter amount to deposit: ₹";
    cin >> amt;
    if (amt <= 0) {
        cout << "Invalid amount.\n";
        return;
    }
    portfolio.deposit(amt);
    cout << "Amount deposited successfully.\n";
    cout << "Current Balance: ₹"<< portfolio.getBalance() << endl;
}



void PortfolioService::withdrawCash() {
    double amt;
    cout << "\nEnter amount to withdraw: ₹";
    cin >> amt;
    if (portfolio.withdraw(amt)) {
        cout << "Withdrawal successful.\n";
        cout << "Current Balance: ₹"<< portfolio.getBalance() << endl;
    }
    else {
        cout << "Withdrawal failed.\n";
        cout << "Insufficient balance or invalid amount.\n";
    }
}



void PortfolioService::buyStock() {
    cout << "\nStock BUY operation will be implemented next.\n";
}



void PortfolioService::sellStock() {
    cout << "\nStock SELL operation will be implemented next.\n";
}



void PortfolioService::buyMutualFund() {
    cout << "\nMutual Fund BUY operation will be implemented next.\n";
}



void PortfolioService::sellMutualFund() {
    cout << "\nMutual Fund SELL operation will be implemented next.\n";
}



void PortfolioService::viewTransactions() {
    cout << "\nTransaction history will be implemented next.\n";
}