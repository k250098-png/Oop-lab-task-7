#include <iostream>
using namespace std;


class Currency {
protected:
    double amount;
    string currencyCode;
    string currencySymbol;
    double exchangeRate; 

public:
    Currency(double amt, string code, string symbol, double rate)
        : amount(amt), currencyCode(code),
          currencySymbol(symbol), exchangeRate(rate) {}


    virtual double convertToBase() {
        return amount / exchangeRate;
    }

   
    double convertTo(double targetRate) {
        double base = convertToBase();
        return base * targetRate;
    }

    virtual void displayCurrency() {
        cout << currencySymbol << amount
             << " (" << currencyCode << ")" << endl;
    }

    virtual ~Currency() {}
};


class Dollar : public Currency {
public:
    Dollar(double amt)
        : Currency(amt, "USD", "$", 1.0) {}

    double convertToBase() override {
        return amount; 
    }

    void displayCurrency() override {
        cout << "$" << amount << " USD" << endl;
    }
};


class Euro : public Currency {
public:
    Euro(double amt)
        : Currency(amt, "EUR", "€", 0.92) {}

    double convertToBase() override {
        return amount / exchangeRate;
    }

    void displayCurrency() override {
        cout << "€" << amount << " EUR" << endl;
    }
};


class Rupee : public Currency {
public:
    Rupee(double amt)
        : Currency(amt, "PKR", "Rs ", 278.0) {}

    double convertToBase() override {
        return amount / exchangeRate;
    }

    void displayCurrency() override {
        cout << "Rs " << amount << " PKR" << endl;
    }
};


int main() {
    Currency* c;

    Dollar d(100);     
    Euro e(100);       
    Rupee r(10000);    

    
    c = &d;
    c->displayCurrency();
    cout << "In USD: " << c->convertToBase() << endl;
    cout << "In PKR: " << c->convertTo(278.0) << endl;

    cout << endl;

    
    c = &e;
    c->displayCurrency();
    cout << "In USD: " << c->convertToBase() << endl;
    cout << "In PKR: " << c->convertTo(278.0) << endl;

    cout << endl;

    
    c = &r;
    c->displayCurrency();
    cout << "In USD: " << c->convertToBase() << endl;
    cout << "In EUR: " << c->convertTo(0.92) << endl;

    return 0;
}