/**************************************************************************/
/* File Name: Portfolio.cpp                                               */
/* Author: Christopher Frias                                              */
/* Purpose: Implements the Portfolio class methods for managing a         */
/*          collection of cryptocurrencies. Provides functionality to     */
/*          add, display, remove, save, and load cryptos in the portfolio.*/
/*                                                                        */
/* Usage:                                                                 */
/*   Used internally by main.cpp to handle portfolio operations.          */
/*   Requires: Portfolio.h, Crypto.h                                      */
/*                                                                        */
/**************************************************************************/

#include "Portfolio.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// adds a new crypto to the list
void Portfolio::addCrypto(const Crypto& c) {
    holdings.push_back(c);
}

// shows everything in the portfolio
// prints name, symbol, amount, price, and total value
void Portfolio::display() const {
    cout << "your portfolio:\n";
    for (int i = 0; i < holdings.size(); i++) {
        const Crypto& coin = holdings[i];
        cout << coin.name << " (" << coin.symbol << "): "
             << coin.quantity << " coins * $" << coin.priceUSD
             << " = $" << coin.getValueUSD() << endl;
    }
    cout << "total portfolio value: $" << totalValue() << endl;
}

// removes a crypto if the symbol matches (like btc or eth)
// returns true if it was found and deleted 
bool Portfolio::removeCrypto(const string& symbol) {
    for (int i = 0; i < holdings.size(); i++) {
        if (holdings[i].symbol == symbol) {
            holdings.erase(holdings.begin() + i);
            return true;
        }
    }
    return false; // didn’t find it
}

// adds up how much the whole portfolio is worth
double Portfolio::totalValue() const {
    double total = 0.0;
    for (int i = 0; i < holdings.size(); i++) {
        total += holdings[i].getValueUSD();
    }
    return total;
}

// saves portfolio info to a text file (csv style)
// each line is: name,symbol,quantity,price
bool Portfolio::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) return false;

    for (int i = 0; i < holdings.size(); i++) {
        const Crypto& coin = holdings[i];
        out << coin.name << ","
            << coin.symbol << ","
            << fixed << setprecision(8) << coin.quantity << ","
            << fixed << setprecision(2) << coin.priceUSD << endl;
    }
    return true;
}

// loads portfolio data back from a file
// reads each line, splits it by commas, then rebuilds the crypto objects
bool Portfolio::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) return false;

    holdings.clear(); // wipe old data first
    string line;

    while (getline(in, line)) {
        stringstream ss(line);
        string name, symbol, qtyStr, priceStr;
        getline(ss, name, ',');
        getline(ss, symbol, ',');
        getline(ss, qtyStr, ',');
        getline(ss, priceStr, ',');

        // only add if everything looks valid
        if (!name.empty() && !symbol.empty() && !qtyStr.empty() && !priceStr.empty()) {
            double qty = stod(qtyStr);
            double price = stod(priceStr);
            Crypto c(name, symbol, qty);
            c.priceUSD = price;
            holdings.push_back(c);
        }
    }
    return true;
}