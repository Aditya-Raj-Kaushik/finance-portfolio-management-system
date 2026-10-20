# Finance Portfolio Management System

A C++-based finance portfolio management system designed to model investment holdings, cash management, and transaction processing for stocks and mutual funds. The project is being developed using object-oriented programming principles, with a focus on building a structured financial domain model before implementing transaction logic and backend integration.

## Project Overview

The system is designed to represent how an investment portfolio manages different asset classes. Stocks and mutual funds have separate data models and position structures because they differ in how they are purchased, valued, and tracked. Stocks are managed using shares and execution prices, while mutual funds are represented using units and NAV (Net Asset Value).

The project currently focuses on developing the core C++ classes, their relationships, and the data structures required to manage holdings. The long-term goal is to extend the application into a backend-driven finance platform with a C++ REST API, a React frontend, and persistent database storage.

## Architecture

The application follows an object-oriented structure in which individual classes represent financial entities and their operations. The `Stock` and `MutualFund` classes store asset-specific information, while `StockPosition` and `MutualFundPosition` maintain the user's holdings using hashmaps. The `Cash` class is responsible for tracking available funds, and the transaction hierarchy separates common transaction information from stock-specific and mutual-fund-specific details.

The transaction system uses a base `Transaction` class with two derived classes, `StockTransaction` and `MutualFundTransaction`. The base class stores common attributes such as transaction ID, transaction type, total amount, and timestamp. The derived classes store their respective asset object and trading information, including shares and execution price for stocks, and units and NAV for mutual funds.

## Core Components

**Stock and Market Data:** The `Stock` class represents an equity instrument with attributes for its name, symbol, sector, fundamentals, and market data. The class uses dynamic memory for the stock symbol, and copy management is being handled to support safe object copying when stock objects are stored in other classes.

**Mutual Fund:** The `MutualFund` class represents a mutual fund with its name, fund type, NAV, fund size, minimum investment, and return information. Mutual fund holdings are tracked through units and average buying NAV rather than stock shares.

**Position Management:** `StockPosition` uses `unordered_map<string, Position>` to store stock holdings by their symbol. The `Position` structure contains a `Stock` object, average buying price, and quantity. Similarly, `MutualFundPosition` uses a hashmap to store mutual fund holdings through `MutualFundHolding`, which contains a mutual fund object, average buying NAV, and units.

**Cash Management:** The `Cash` class maintains the available cash balance and provides operations for depositing and withdrawing money. The current implementation includes basic balance validation, with the intention of integrating cash movements into the transaction and portfolio workflow.

**Transaction Management:** The transaction hierarchy separates shared transaction attributes from asset-specific information. `StockTransaction` calculates the transaction amount using shares and execution price, while `MutualFundTransaction` calculates the amount using units and NAV. This structure provides a foundation for tracking investment activity and extending the system with portfolio updates, transaction history, and profit/loss calculations.

## Current Development Status

The initial domain classes and position structures have been developed, including Stock, MutualFund, Position, StockPosition, MutualFundPosition, Cash, and the transaction hierarchy. The project is currently focused on strengthening the class design, implementing the remaining transaction and portfolio operations, and ensuring that object copying and memory management are handled correctly.

The next development stage is to build the `Portfolio` class, which will bring together cash, stock holdings, mutual fund holdings, and transaction records. After the core portfolio logic is established, the system can be extended into a console-based application for testing and user interaction.

## Planned Development

The project will progress from a core C++ domain model into a complete portfolio management application. Planned features include transaction processing for buying and selling stocks and mutual funds, weighted average buying price calculations, cash balance updates, portfolio valuation, transaction history, and profit/loss tracking.

Once the core functionality is stable, the application can be extended with database persistence and a web-based interface. The planned backend stack includes C++ with Crow for REST API development, React with Vite for the frontend, and MySQL for storing investment and transaction data.

## Technology Stack

* **Language:** C++
* **Programming Concepts:** Object-Oriented Programming, Inheritance, Encapsulation, Dynamic Memory Management, STL Containers
* **Data Structures:** `unordered_map`, custom structures, class-based domain models
* **Planned Backend:** C++ with Crow
* **Planned Frontend:** React.js with Vite
* **Planned Database:** MySQL

## Project Goal

The goal of this project is to develop a structured finance application while gaining practical experience in C++ software design, financial domain modeling, and backend development. The system is being built incrementally, starting with the core classes and gradually introducing transaction processing, portfolio management, persistence, and web integration.


## Transaction History

The application supports CSV-based transaction history for recording stock trades.

### Features
- Records stock buy and sell transactions.
- Stores transaction IDs, transaction type, stock symbol, quantity, execution price, and total amount.
- Adds a timestamp to each transaction.
- Appends new records to a CSV file to preserve existing history.
- Uses `data/transactions.csv` for transaction storage.

### CSV Storage Format

```csv
transaction_id,type,symbol,quantity,execution_price_inr,total_amount_inr,timestamp
```

**Note:** Transaction history is stored locally in a CSV file. Cash balances and portfolio holdings are not persisted between application runs yet.
