#include "Portfolio.h"

Portfolio::Portfolio() : cash(0.0) {
}

Portfolio::Portfolio(double initialBalance) : cash(initialBalance) {
}

Portfolio::~Portfolio() {
}

double Portfolio::getBalance() {
    return cash.getBalance();
}

void Portfolio::deposit(double amount) {
    cash.deposit(amount);
}

bool Portfolio::withdraw(double amount) {
    return cash.withdraw(amount);
}

StockPosition& Portfolio::getStockPositions() {
    return stockPositions;
}

MutualFundPosition& Portfolio::getMutualFundPositions() {
    return mutualFundPositions;
}