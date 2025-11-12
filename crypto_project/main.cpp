/*************************************************************************/
/* File Name: main.cpp                                                   */
/* Author: Christopher Frias                                             */
/* Purpose: Entry point for the Crypto Portfolio Tracker program.        */
/*          This program allows users to manage their cryptocurrency     */
/*          portfolio by adding, viewing, removing, saving, and loading  */
/*          crypto assets.                                               */
/*                                                                       */
/* Usage:                                                                */
/*   Compile: g++ main.cpp Portfolio.cpp Crypto.cpp -o {name}            */
/*   Run:     ./{name}                                                   */
/*                                                                       */
/*************************************************************************/
 
#include <iostream>
#include "Crypto.h"
#include "Portfolio.h"

using namespace std;

int main() {
    Portfolio myPortfolio; // keeps track of all the user's cryptos
    int choice;            // stores the user’s menu selection

    while (true) {
        // show the main menu
        cout << "\n=== crypto portfolio menu ===\n";
        cout << "1. Add a crypto\n";
        cout << "2. View portfolio\n";
        cout << "3. Remove a crypto\n";
        cout << "4. Save portfolio\n";
        cout << "5. Load portfolio\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                // add a new crypto
                string name, symbol;
                double quantity, price;

                cout << "enter coin name: ";
                cin >> ws; // clears any leftover newline
                getline(cin, name);

                cout << "enter symbol (like btc or eth): ";
                cin >> symbol;

                cout << "enter quantity owned: ";
                cin >> quantity;

                cout << "enter current price (usd): ";
                cin >> price;

                Crypto newCoin(name, symbol, quantity);
                newCoin.priceUSD = price;

                myPortfolio.addCrypto(newCoin);
                cout << "coin added.\n";
                break;
            }

            case 2:
                // show everything in the portfolio
                myPortfolio.display();
                break;

            case 3: {
                // remove a crypto using its symbol
                string symbol;
                cout << "enter symbol of crypto to remove: ";
                cin >> symbol;

                if (myPortfolio.removeCrypto(symbol))
                    cout << "removed successfully.\n";
                else
                    cout << "could not find that crypto.\n";
                break;
            }

            case 4:
                // save the current portfolio to a file
                if (myPortfolio.saveToFile("portfolio.txt"))
                    cout << "portfolio saved.\n";
                else
                    cout << "failed to save.\n";
                break;

            case 5:
                // load portfolio data from file
                if (myPortfolio.loadFromFile("portfolio.txt"))
                    cout << "portfolio loaded.\n";
                else
                    cout << "failed to load.\n";
                break;

            case 6:
                // exit the program
                cout << "Goodbye.\n";
                return 0;

            default:
                // handles invalid input
                cout << "invalid choice, try again.\n";
                break;
        }
    }

    return 0;
}
