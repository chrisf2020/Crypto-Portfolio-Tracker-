/*************************************************************************/
/* File Name: Portfolio.h                                                */
/* Author: Christopher Frias                                             */
/* Purpose: Declares the Portfolio class, which manages a collection of  */
/*          Crypto objects. Provides operations to add, display, remove, */
/*          save, and load cryptocurrencies.                             */
/*                                                                       */
/* Usage:                                                                */
/*   Header for main.cpp and link with Portfolio.cpp.                    */
/*   Requires: Crypto.h                                                  */
/*************************************************************************/
 

#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <vector>
#include <string>
#include "Crypto.h"

class Portfolio {
private:
    std::vector<Crypto> holdings;  // stores all the user's cryptos

public:
    // adds a crypto to the portfolio
    void addCrypto(const Crypto& c);

    // shows all cryptos and the total portfolio value
    void display() const;

    // gets the total usd value of everything in the portfolio
    double totalValue() const;

    // removes a crypto by its symbol (like btc)
    bool removeCrypto(const std::string& symbol);

    // saves portfolio data to a text file (csv format)
    bool saveToFile(const std::string& filename) const;

    // loads portfolio data from a text file
    bool loadFromFile(const std::string& filename);
};

#endif // portfolio_h