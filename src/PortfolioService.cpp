#include "PortfolioService.h"
#include "Stock.h"
#include "Position.h"
#include "Fundamentals.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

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
    std::string symbol;
    int quantity;

    std::cout << "\nEnter stock symbol: ";
    std::cin >> symbol;

    std::transform(
        symbol.begin(),
        symbol.end(),
        symbol.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        }
    );

    std::cout << "Enter quantity: ";

    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cout << "Invalid quantity.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    try {
        // Fetch the stock's quote in its native currency.
        Marketdata marketData =
            marketDataService.getMarketData(symbol);

        double nativePrice = marketData.getPrice();
        std::string currency = marketData.getCurrency();

        if (nativePrice <= 0.0) {
            std::cout << "Invalid stock price.\n";
            return;
        }

        // Convert the native quote currency into INR.
        double exchangeRate =
            marketDataService.getExchangeRate(currency, "INR");

        double priceInINR = nativePrice * exchangeRate;
        double totalCost = priceInINR * quantity;

        if (!std::isfinite(totalCost) || totalCost <= 0.0) {
            std::cout << "Invalid purchase cost.\n";
            return;
        }

        if (portfolio.getBalance() < totalCost) {
            std::cout << "Insufficient cash balance.\n";
            std::cout << "Required: INR " << totalCost << '\n';
            std::cout << "Available: INR "
                      << portfolio.getBalance() << '\n';
            return;
        }

        // Prepare the stock object.
        std::vector<char> symbolBuffer(
            symbol.begin(), symbol.end()
        );
        symbolBuffer.push_back('\0');

        Stock stock(
            symbol,
            symbolBuffer.data(),
            "Unknown",
            Fundamentals(),
            marketData
        );

        StockPosition& positions =
            portfolio.getStockPositions();

        Position* existing =
            positions.getPosition(symbol);

        int newQuantity = quantity;
        double averagePrice = priceInINR;

        if (existing != nullptr) {
            newQuantity += existing->qty;

            averagePrice =
                (static_cast<double>(existing->avg_buy_price)
                    * existing->qty
                 + totalCost)
                / newQuantity;
        }

        Position updatedPosition(
            stock,
            static_cast<float>(averagePrice),
            newQuantity
        );

        // Update the position before deducting cash.
        // If insertion throws, the cash balance remains unchanged.
        positions.addPosition(symbol, updatedPosition);

        if (!portfolio.withdraw(totalCost)) {
            std::cout
                << "Purchase failed during cash deduction.\n";
            return;
        }

        std::cout << "\nStock purchased successfully!\n";
        std::cout << "Symbol: " << symbol << '\n';
        std::cout << "Quantity purchased: " << quantity << '\n';
        std::cout << "Stock price: "
                  << nativePrice << ' ' << currency << '\n';
        std::cout << "Exchange rate: 1 " << currency
                  << " = " << exchangeRate << " INR\n";
        std::cout << "Price per share in INR: "
                  << priceInINR << '\n';
        std::cout << "Total cost in INR: "
                  << totalCost << '\n';
        std::cout << "Total shares held: "
                  << newQuantity << '\n';
        std::cout << "Average buy cost per share in INR: "
                  << averagePrice << '\n';
        std::cout << "Remaining cash in INR: "
                  << portfolio.getBalance() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "Stock purchase failed: "
                  << e.what() << '\n';
    }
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