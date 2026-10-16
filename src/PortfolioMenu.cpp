#include "PortfolioMenu.h"
#include <iostream>

using namespace std;

PortfolioMenu::PortfolioMenu()
{
}

void PortfolioMenu::displayMenu()
{

    cout << "     FINANCE PORTFOLIO MANAGEMENT\n";
    cout << "========================================\n";
    cout << "1. View Portfolio\n";
    cout << "2. Deposit Cash\n";
    cout << "3. Withdraw Cash\n";
    cout << "4. Buy Stock\n";
    cout << "5. Sell Stock\n";
    cout << "6. Buy Mutual Fund\n";
    cout << "7. Sell Mutual Fund\n";
    cout << "8. View Transactions\n";
    cout << "9. Search Stock / View Quote\n";
    cout << "10. Exit\n";
    cout << "========================================\n";
}

void PortfolioMenu::start()
{

    int choice;

    do
    {

        displayMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {

        case 1:
            service.viewPortfolio();
            break;

        case 2:
            service.depositCash();
            break;

        case 3:
            service.withdrawCash();
            break;

        case 4:
            service.buyStock();
            break;

        case 5:
            service.sellStock();
            break;

        case 6:
            service.buyMutualFund();
            break;

        case 7:
            service.sellMutualFund();
            break;

        case 8:
            service.viewTransactions();
            break;

        case 9:
            service.searchStock();
            break;

        case 10:
            cout << "\nExiting application...\n";
            break;

        default:
            cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 10);
}