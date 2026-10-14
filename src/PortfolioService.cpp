#include "PortfolioService.h"
#include <iostream>
#include "PortfolioService.h"
#include "Stock.h"
#include "Position.h"
#include "Fundamentals.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>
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
        // Fetch the latest available quote.
        Marketdata marketData =
            marketDataService.getMarketData(symbol);

        double price = marketData.getPrice();
        double totalCost = price * quantity;

        if (price <= 0 || totalCost <= 0) {
            std::cout << "Invalid market price.\n";
            return;
        }

        // Portfolio cash is currently denominated in INR.
        if (marketData.getCurrency() != "INR") {
            std::cout
                << "Purchase rejected: this portfolio currently "
                << "supports INR-denominated stocks only.\n"
                << "Received quote currency: "
                << marketData.getCurrency() << '\n';
            return;
        }

        if (portfolio.getBalance() < totalCost) {
            std::cout << "Insufficient cash balance.\n";
            std::cout << "Required: ₹" << totalCost << '\n';
            std::cout << "Available: ₹"
                      << portfolio.getBalance() << '\n';
            return;
        }

        // Stock owns a copy of the supplied symbol.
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
        double averagePrice = price;

        if (existing != nullptr) {
            newQuantity += existing->qty;

            averagePrice =
                (static_cast<double>(existing->avg_buy_price)
                    * existing->qty
                 + totalCost)
                / newQuantity;
        }

        // Deduct cash only after validating the quote and balance.
        if (!portfolio.withdraw(totalCost)) {
            std::cout << "Purchase failed during cash deduction.\n";
            return;
        }

        Position updatedPosition(
            stock,
            static_cast<float>(averagePrice),
            newQuantity
        );

        positions.addPosition(symbol, updatedPosition);

        std::cout << "\nStock purchased successfully!\n";
        std::cout << "Symbol: " << symbol << '\n';
        std::cout << "Quantity purchased: " << quantity << '\n';
        std::cout << "Execution price: ₹" << price << '\n';
        std::cout << "Total cost: ₹" << totalCost << '\n';
        std::cout << "Total shares held: "
                  << newQuantity << '\n';
        std::cout << "Average buy price: ₹"
                  << averagePrice << '\n';
        std::cout << "Remaining cash: ₹"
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