#Finance Portfolio Management System


A C++ based finance portfolio management system for managing different types of investments, tracking transactions, and analyzing portfolio performance.

The project is being developed with a focus on C++ OOP, polymorphism, modular design, and financial domain concepts. The initial implementation focuses on stocks and the supporting components required to represent market data, fundamentals, and returns.

Current Structure

The project currently contains:

Fundamentals — stores fundamental metrics related to an investment.
MarketData — handles market-related information such as price and market values.
Returns — represents return-related information.
Stock — represents a stock investment and uses the above components.

The investment hierarchy will be extended with:

Investment
├── Stock
├── MutualFund
└── Bond

Portfolio will manage the investments held by a user, while Transaction will maintain records of buying and selling activities.

Planned Features
Portfolio creation and management
Stock investment management
Mutual fund management
Bond management
Buy and sell transactions
Transaction history
Profit and loss calculation
Short-term and long-term gain tracking
Portfolio valuation
Market data integration
Persistent data storage
Real-time/periodic market data updates
Reports and portfolio analytics
Project Structure
finance-portfolio-management-system/
│
├── include/        # Header files
├── src/            # C++ implementations
├── app/            # Application entry point
├── data/           # Project data
├── docs/            # Documentation and UML diagrams
│
├── README.md
├── .gitignore
└── Makefile
C++ Concepts Used

The project is intended to cover practical usage of:

Classes and objects
Encapsulation
Constructors and destructors
Inheritance
Abstract classes
Virtual functions
Runtime polymorphism
Composition and aggregation
Operator overloading
Exception handling
File handling
STL containers
Dynamic memory management
UML

The system is designed around the following core relationship:

                       Investment
                      <<abstract>>
                     /     |      \
                    /      |       \
                 Stock  MutualFund  Bond
                    \      |       /
                     \     |      /
                       Portfolio
                           |
                     Transactions

Detailed UML diagrams are available in the docs/ directory.

Build

The project uses C++23.

Example compilation:

g++ -std=c++23 src/*.cpp app/main.cpp -Iinclude -o finance_app

Run:

./finance_app

On Windows:

finance_app.exe
Status

Work in progress.

The project is being built incrementally, starting with the core investment classes and gradually moving toward portfolio management, transaction handling, persistence, and market-data integration.