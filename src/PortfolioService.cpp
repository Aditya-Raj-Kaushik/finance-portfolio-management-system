#include "PortfolioService.h"
#include "Stock.h"
#include "Position.h"
#include "Fundamentals.h"
#include "StockTransactions.h"

#include <fstream>
#include <ctime>
#include <sstream>
#include <limits>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

static int saveStockTransaction(
    const string &type,
    const string &symbol,
    int quantity,
    double executionPrice)
{
    const string filePath = "data/transactions.csv";

    int nextId = 1;
    ifstream input(filePath);
    string line;

    getline(input, line);

    while (getline(input, line))
    {
        size_t comma = line.find(',');

        if (comma != string::npos)
        {
            try
            {
                int id = stoi(line.substr(0, comma));
                nextId = max(nextId, id + 1);
            }
            catch (const exception &)
            {
                throw runtime_error(
                    "Invalid transaction ID in CSV file.");
            }
        }
    }

    input.close();

    const time_t now = time(nullptr);
    const tm *localTime = localtime(&now);

    if (localTime == nullptr)
    {
        throw runtime_error("Unable to generate transaction timestamp.");
    }

    ostringstream timestamp;
    timestamp << put_time(localTime, "%Y-%m-%d %H:%M:%S");

    ofstream output(filePath, ios::app);

    if (!output.is_open())
    {
        throw runtime_error(
            "Cannot open data/transactions.csv. Check that the data folder exists.");
    }

    const double totalAmount = executionPrice * quantity;

    if (!isfinite(executionPrice) || executionPrice <= 0.0 ||
        !isfinite(totalAmount) || totalAmount <= 0.0)
    {
        throw runtime_error("Invalid transaction amount.");
    }

    output << nextId << ','
           << type << ','
           << symbol << ','
           << quantity << ','
           << fixed << setprecision(2) << executionPrice << ','
           << totalAmount << ','
           << timestamp.str() << '\n';

    output.flush();

    if (!output)
    {
        throw runtime_error("Failed to write transaction to CSV.");
    }

    output.close();

    if (!output)
    {
        throw runtime_error("Failed to close transaction CSV file.");
    }

    return nextId;
}

PortfolioService::PortfolioService()
    : portfolio(50000.0),
      nextTransactionId(1)
{
}

void PortfolioService::viewPortfolio()
{
    cout << "\n========== PORTFOLIO SUMMARY ==========\n";
    cout << "Available Cash: INR " << portfolio.getBalance() << '\n';
    cout << fixed << setprecision(2);

    StockPosition &stockPositions = portfolio.getStockPositions();
    const auto &positions = stockPositions.getAllPositions();

    double totalInvested = 0.0;
    double totalMarketValue = 0.0;

    if (positions.empty())
    {
        cout << "No stock holdings yet.\n";
    }

    for (const auto &entry : positions)
    {
        const string &symbol = entry.first;
        const Position &position = entry.second;

        try
        {
            Marketdata marketData =
                marketDataService.getMarketData(symbol);

            double nativePrice = marketData.getPrice();
            string currency = marketData.getCurrency();

            if (!isfinite(nativePrice) || nativePrice <= 0.0)
            {
                cout << "\n"
                     << symbol
                     << ": Invalid market price; skipped.\n";
                continue;
            }

            double exchangeRate =
                marketDataService.getExchangeRate(currency, "INR");

            if (!isfinite(exchangeRate) || exchangeRate <= 0.0)
            {
                cout << "\n"
                     << symbol
                     << ": Invalid exchange rate; skipped.\n";
                continue;
            }

            double currentPriceINR = nativePrice * exchangeRate;
            double investedAmount =
                static_cast<double>(position.avg_buy_price) * position.qty;
            double currentValue = currentPriceINR * position.qty;
            double unrealizedPnL = currentValue - investedAmount;

            totalInvested += investedAmount;
            totalMarketValue += currentValue;

            cout << "\n---------------------------------------\n";
            cout << "Symbol: " << symbol << '\n';
            cout << "Quantity: " << position.qty << '\n';
            cout << "Average Buy Price: INR "
                 << position.avg_buy_price << '\n';
            cout << "Current Market Price: "
                 << nativePrice << ' ' << currency << '\n';
            cout << "Current Price in INR: "
                 << currentPriceINR << '\n';
            cout << "Invested Amount: INR "
                 << investedAmount << '\n';
            cout << "Current Market Value: INR "
                 << currentValue << '\n';
            cout << "Unrealized P/L: INR "
                 << unrealizedPnL << '\n';
        }
        catch (const exception &e)
        {
            cout << "\n"
                 << symbol
                 << ": Unable to fetch valuation: "
                 << e.what() << '\n';
        }
    }

    cout << "\n============== TOTALS =================\n";
    cout << "Total Invested: INR " << totalInvested << '\n';
    cout << "Current Stock Value: INR "
         << totalMarketValue << '\n';
    cout << "Unrealized P/L: INR "
         << totalMarketValue - totalInvested << '\n';
    cout << "Cash Balance: INR " << portfolio.getBalance() << '\n';
    cout << "Total Portfolio Value: INR "
         << portfolio.getBalance() + totalMarketValue << '\n';
    cout << "=======================================\n";
}

void PortfolioService::depositCash()
{
    double amt;
    cout << "\nEnter amount to deposit: ₹";
    cin >> amt;
    if (amt <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }
    portfolio.deposit(amt);
    cout << "Amount deposited successfully.\n";
    cout << "Current Balance: ₹" << portfolio.getBalance() << endl;
}

void PortfolioService::withdrawCash()
{
    double amt;
    cout << "\nEnter amount to withdraw: ₹";
    cin >> amt;
    if (portfolio.withdraw(amt))
    {
        cout << "Withdrawal successful.\n";
        cout << "Current Balance: ₹" << portfolio.getBalance() << endl;
    }
    else
    {
        cout << "Withdrawal failed.\n";
        cout << "Insufficient balance or invalid amount.\n";
    }
}

void PortfolioService::buyStock()
{
    std::string symbol;
    int quantity;

    std::cout << "\nEnter stock symbol: ";
    std::cin >> symbol;

    std::transform(
        symbol.begin(),
        symbol.end(),
        symbol.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        });

    std::cout << "Enter quantity: ";

    if (!(std::cin >> quantity) || quantity <= 0)
    {
        std::cout << "Invalid quantity.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }

    try
    {
        // 1. Fetch market data
        Marketdata marketData =
            marketDataService.getMarketData(symbol);

        const double nativePrice = marketData.getPrice();
        const std::string currency = marketData.getCurrency();

        // 2. Validate market price
        if (!std::isfinite(nativePrice) || nativePrice <= 0.0)
        {
            std::cout << "Invalid stock price.\n";
            return;
        }

        // 3. Fetch and validate exchange rate
        const double exchangeRate =
            marketDataService.getExchangeRate(currency, "INR");

        if (!std::isfinite(exchangeRate) || exchangeRate <= 0.0)
        {
            std::cout << "Invalid exchange rate.\n";
            return;
        }

        // 4. Calculate and validate purchase cost
        const double priceInINR = nativePrice * exchangeRate;
        const double totalCost = priceInINR * quantity;

        if (!std::isfinite(priceInINR) || priceInINR <= 0.0 ||
            !std::isfinite(totalCost) || totalCost <= 0.0)
        {
            std::cout << "Invalid purchase cost.\n";
            return;
        }

        const double availableBalance = portfolio.getBalance();

        if (!std::isfinite(availableBalance) ||
            availableBalance < totalCost)
        {
            std::cout << "Insufficient cash balance.\n";
            std::cout << "Required: INR " << totalCost << '\n';
            std::cout << "Available: INR "
                      << availableBalance << '\n';
            return;
        }

        // 5. Prepare stock and the updated position
        std::vector<char> symbolBuffer(
            symbol.begin(), symbol.end());
        symbolBuffer.push_back('\0');

        Stock stock(
            symbol,
            symbolBuffer.data(),
            "Unknown",
            Fundamentals(),
            marketData);

        StockPosition &positions = portfolio.getStockPositions();
        Position *existing = positions.getPosition(symbol);

        int newQuantity = quantity;
        double averagePrice = priceInINR;

        if (existing != nullptr)
        {
            // Prevent integer overflow when adding shares
            if (existing->qty < 0 ||
                quantity > std::numeric_limits<int>::max() - existing->qty)
            {
                std::cout << "Total share quantity is too large.\n";
                return;
            }

            newQuantity = existing->qty + quantity;

            const double existingCost =
                existing->avg_buy_price * existing->qty;

            const double combinedCost = existingCost + totalCost;

            if (!std::isfinite(existingCost) ||
                !std::isfinite(combinedCost) ||
                newQuantity <= 0)
            {
                std::cout << "Invalid updated position value.\n";
                return;
            }

            averagePrice = combinedCost / newQuantity;

            if (!std::isfinite(averagePrice) || averagePrice <= 0.0)
            {
                std::cout << "Invalid average purchase price.\n";
                return;
            }
        }

        Position updatedPosition(
            stock,
            averagePrice,
            newQuantity);

        // 6. Deduct cash before committing the new holding
        if (!portfolio.withdraw(totalCost))
        {
            std::cout << "Purchase failed during cash deduction.\n";
            return;
        }

        // 7. Update the holding; restore cash if this operation fails
        try
        {
            positions.addPosition(symbol, updatedPosition);
            saveStockTransaction("BUY", symbol, quantity, priceInINR);
        }
        catch (...)
        {
            portfolio.deposit(totalCost);
            throw;
        }

        // 8. Report successful purchase
        std::cout << "\n========== STOCK PURCHASED ==========\n";
        std::cout << "Symbol: " << symbol << '\n';
        std::cout << "Quantity purchased: " << quantity << '\n';
        std::cout << "Stock price: " << nativePrice
                  << ' ' << currency << '\n';
        std::cout << "Exchange rate: 1 " << currency
                  << " = " << exchangeRate << " INR\n";
        std::cout << "Price per share in INR: " << priceInINR << '\n';
        std::cout << "Total cost in INR: " << totalCost << '\n';
        std::cout << "Total shares held: " << newQuantity << '\n';
        std::cout << "Average buy cost per share in INR: "
                  << averagePrice << '\n';
        std::cout << "Remaining cash in INR: "
                  << portfolio.getBalance() << '\n';
        std::cout << "=====================================\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Stock purchase failed: "
                  << e.what() << '\n';
    }
}


void PortfolioService::sellStock()
{
    string symbol;
    int quantity;

    cout << "\nEnter stock symbol to sell: ";
    cin >> symbol;

    transform(
        symbol.begin(),
        symbol.end(),
        symbol.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(toupper(c));
        });

    cout << "Enter quantity to sell: ";

    if (!(cin >> quantity) || quantity <= 0)
    {
        cout << "Invalid quantity.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    try
    {
        StockPosition &positions = portfolio.getStockPositions();
        Position *existing = positions.getPosition(symbol);

        if (existing == nullptr || existing->qty <= 0)
        {
            cout << "You do not own any shares of "
                 << symbol << ".\n";
            return;
        }

        if (quantity > existing->qty)
        {
            cout << "Insufficient shares.\n";
            cout << "Shares owned: " << existing->qty << '\n';
            cout << "Quantity requested: " << quantity << '\n';
            return;
        }

        const int oldQuantity = existing->qty;
        const double averageBuyPrice = existing->avg_buy_price;
        const Stock originalStock = existing->stk;

        if (!isfinite(averageBuyPrice) || averageBuyPrice <= 0.0)
        {
            cout << "Invalid average purchase price.\n";
            return;
        }

        // 1. Fetch and validate market data.
        Marketdata marketData = marketDataService.getMarketData(symbol);

        const double nativePrice = marketData.getPrice();
        const string currency = marketData.getCurrency();

        if (!isfinite(nativePrice) || nativePrice <= 0.0)
        {
            cout << "Invalid market price received.\n";
            return;
        }

        // 2. Fetch and validate exchange rate.
        const double exchangeRate =
            marketDataService.getExchangeRate(currency, "INR");

        if (!isfinite(exchangeRate) || exchangeRate <= 0.0)
        {
            cout << "Invalid exchange rate received.\n";
            return;
        }

        // 3. Calculate sale values.
        const double priceInINR = nativePrice * exchangeRate;
        const double proceeds = priceInINR * quantity;
        const double costBasis = averageBuyPrice * quantity;

        if (!isfinite(priceInINR) || priceInINR <= 0.0 ||
            !isfinite(proceeds) || proceeds <= 0.0 ||
            !isfinite(costBasis) || costBasis <= 0.0)
        {
            cout << "Invalid sale value or cost basis.\n";
            return;
        }

        const double realizedPnL = proceeds - costBasis;
        const int remainingQuantity = oldQuantity - quantity;

        if (!isfinite(realizedPnL))
        {
            cout << "Invalid realized profit/loss calculation.\n";
            return;
        }

        // 4. Prepare the updated position.
        Position updatedPosition(
            originalStock,
            averageBuyPrice,
            remainingQuantity);

        // 5. Record the sale before modifying holdings or cash.
        saveStockTransaction("SELL", symbol, quantity, priceInINR);

        // 6. Update holdings.
        if (remainingQuantity == 0)
        {
            positions.removePosition(symbol);
        }
        else
        {
            positions.addPosition(symbol, updatedPosition);
        }

        // 7. Deposit the proceeds exactly once.
        try
        {
            portfolio.deposit(proceeds);
        }
        catch (...)
        {
            // Restore the original holding if the deposit fails.
            Position originalPosition(
                originalStock,
                averageBuyPrice,
                oldQuantity);

            positions.addPosition(symbol, originalPosition);
            throw;
        }

        // 8. Display the completed sale.
        cout << "\n========== STOCK SOLD ==========\n";
        cout << "Symbol: " << symbol << '\n';
        cout << "Quantity sold: " << quantity << '\n';
        cout << "Market price: " << nativePrice
             << ' ' << currency << '\n';
        cout << "Exchange rate: 1 " << currency
             << " = " << exchangeRate << " INR\n";
        cout << "Sale price per share (INR): "
             << priceInINR << '\n';
        cout << "Total proceeds (INR): " << proceeds << '\n';
        cout << "Cost basis (INR): " << costBasis << '\n';
        cout << "Realized P/L (INR): " << realizedPnL << '\n';
        cout << "Remaining shares: " << remainingQuantity << '\n';
        cout << "Cash balance (INR): "
             << portfolio.getBalance() << '\n';
        cout << "================================\n";
    }
    catch (const exception &e)
    {
        cout << "Stock sale failed: " << e.what() << '\n';
    }
}


void PortfolioService::buyMutualFund()
{
    cout << "\nMutual Fund BUY operation will be implemented next.\n";
}

void PortfolioService::sellMutualFund()
{
    cout << "\nMutual Fund SELL operation will be implemented next.\n";
}

void PortfolioService::viewTransactions()
{
    const string filePath = "data/transactions.csv";
    ifstream input(filePath);

    if (!input.is_open())
    {
        cout << "\nNo transaction history found.\n";
        cout << "Expected file: " << filePath << '\n';
        return;
    }

    string line;

    // Skip the CSV header.
    if (!getline(input, line))
    {
        cout << "\nTransaction history is empty.\n";
        return;
    }

    cout << "\n================ TRANSACTION HISTORY ================\n";
    cout << left
         << setw(5) << "ID"
         << setw(8) << "Type"
         << setw(10) << "Symbol"
         << setw(10) << "Qty"
         << setw(18) << "Price (INR)"
         << setw(18) << "Total (INR)"
         << "Timestamp\n";

    cout << string(100, '-') << '\n';

    bool found = false;

    while (getline(input, line))
    {
        if (line.empty())
        {
            continue;
        }

        istringstream row(line);

        string id, type, symbol, quantity;
        string executionPrice, totalAmount, timestamp;

        if (!getline(row, id, ',') ||
            !getline(row, type, ',') ||
            !getline(row, symbol, ',') ||
            !getline(row, quantity, ',') ||
            !getline(row, executionPrice, ',') ||
            !getline(row, totalAmount, ',') ||
            !getline(row, timestamp))
        {
            cout << "Skipping malformed CSV row: " << line << '\n';
            continue;
        }

        cout << left
             << setw(5) << id
             << setw(8) << type
             << setw(10) << symbol
             << setw(10) << quantity
             << setw(18) << executionPrice
             << setw(18) << totalAmount
             << timestamp << '\n';

        found = true;
    }

    if (!found)
    {
        cout << "No transactions recorded yet.\n";
    }

    cout << "=====================================================\n";
}

void PortfolioService::searchStock()
{
    string symbol;

    cout << "\nEnter stock symbol to search: ";
    cin >> symbol;

    transform(
        symbol.begin(),
        symbol.end(),
        symbol.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(toupper(c));
        });

    try
    {
        Marketdata marketData =
            marketDataService.getMarketData(symbol);

        double nativePrice = marketData.getPrice();
        string currency = marketData.getCurrency();
        long int volume = marketData.getVolume();

        if (!isfinite(nativePrice) || nativePrice <= 0.0)
        {
            cout << "Invalid market price received.\n";
            return;
        }

        double exchangeRate =
            marketDataService.getExchangeRate(currency, "INR");

        if (!isfinite(exchangeRate) || exchangeRate <= 0.0)
        {
            cout << "Invalid exchange rate received.\n";
            return;
        }

        double priceInINR = nativePrice * exchangeRate;

        cout << "\n========== STOCK QUOTE ==========\n";
        cout << "Symbol: " << symbol << '\n';
        cout << "Quoted Price: " << nativePrice
             << ' ' << currency << '\n';
        cout << "Trading Volume: " << volume << '\n';
        cout << "Exchange Rate: 1 " << currency
             << " = " << exchangeRate << " INR\n";
        cout << "Approximate Price in INR: "
             << priceInINR << '\n';
        cout << "=================================\n";
    }
    catch (const exception &e)
    {
        cout << "Unable to retrieve stock quote: "
             << e.what() << '\n';
    }
}
