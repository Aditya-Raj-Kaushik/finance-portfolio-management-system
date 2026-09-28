#ifndef PORTFOLIO_MENU_H
#define PORTFOLIO_MENU_H

#include "PortfolioService.h"

class PortfolioMenu {
private:
    PortfolioService service;

    void displayMenu();

public:
    PortfolioMenu();

    void start();
};

#endif