#include <iostream>
#include "Portfolio.h"

using namespace std;

int main() {

    Portfolio portfolio(50000.0);

    cout << "Initial Balance: "
         << portfolio.getBalance() << endl;

    portfolio.deposit(10000.0);

    cout << "After Deposit: "
         << portfolio.getBalance() << endl;

    if (portfolio.withdraw(5000.0)) {
        cout << "Withdrawal Successful" << endl;
    } else {
        cout << "Withdrawal Failed" << endl;
    }

    cout << "Final Balance: "
         << portfolio.getBalance() << endl;

    return 0;
}