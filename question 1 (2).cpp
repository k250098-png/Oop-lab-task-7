#include <iostream>
using namespace std;


class Account {
protected:
    int accountNumber;
    double balance;
    string accountHolderName;
    string accountType;

public:
    Account(int accNo, string name, double bal, string type) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
        accountType = type;
    }

   
    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << endl;
    }

    
    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        } else {
            cout << "Insufficient balance!" << endl;
        }
    }

    
    virtual void calculateInterest() {
        cout << "Base account has no interest rules." << endl;
    }

    
    virtual void printStatement() {
        cout << "Balance: " << balance << endl;
    }


    void getAccountInfo() {
        cout << "Account No: " << accountNumber << endl;
        cout << "Name: " << accountHolderName << endl;
        cout << "Type: " << accountType << endl;
    }

    virtual ~Account() {} 
};


class SavingsAccount : public Account {
private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(int accNo, string name, double bal,
                   double rate, double minBal)
        : Account(accNo, name, bal, "Savings") {
        interestRate = rate;
        minimumBalance = minBal;
    }

    void withdraw(double amount) override {
        if (balance - amount >= minimumBalance) {
            balance -= amount;
            cout << "Savings Withdrawn: " << amount << endl;
        } else {
            cout << "Minimum balance violation!" << endl;
        }
    }

    void calculateInterest() override {
        double interest = balance * interestRate / 100;
        cout << "Savings Interest: " << interest << endl;
    }

    void printStatement() override {
        cout << "--- Savings Account Statement ---" << endl;
        getAccountInfo();
        cout << "Balance: " << balance << endl;
    }
};


class CheckingAccount : public Account {
private:
    double transactionFee;

public:
    CheckingAccount(int accNo, string name, double bal, double fee)
        : Account(accNo, name, bal, "Checking") {
        transactionFee = fee;
    }

    void withdraw(double amount) override {
        double total = amount + transactionFee;
        if (total <= balance) {
            balance -= total;
            cout << "Checking Withdrawn: " << amount
                 << " (Fee: " << transactionFee << ")" << endl;
        } else {
            cout << "Insufficient balance!" << endl;
        }
    }

    void printStatement() override {
        cout << "--- Checking Account Statement ---" << endl;
        getAccountInfo();
        cout << "Balance: " << balance << endl;
    }
};


class FixedDepositAccount : public Account {
private:
    double fixedInterestRate;
    string maturityDate;

public:
    FixedDepositAccount(int accNo, string name, double bal,
                        double rate, string date)
        : Account(accNo, name, bal, "Fixed Deposit") {
        fixedInterestRate = rate;
        maturityDate = date;
    }

    void withdraw(double amount) override {
        cout << "Withdrawal not allowed before maturity (" 
             << maturityDate << ")" << endl;
    }

    void calculateInterest() override {
        double interest = balance * fixedInterestRate / 100;
        cout << "FD Interest: " << interest << endl;
    }

    void printStatement() override {
        cout << "--- Fixed Deposit Statement ---" << endl;
        getAccountInfo();
        cout << "Balance: " << balance << endl;
        cout << "Maturity Date: " << maturityDate << endl;
    }
};


int main() {
    Account* acc;

    SavingsAccount s(101, "Ali", 5000, 5, 1000);
    CheckingAccount c(102, "Sara", 3000, 50);
    FixedDepositAccount f(103, "Ahmed", 10000, 7, "2027-01-01");

    acc = &s;
    acc->printStatement();
    acc->calculateInterest();
    acc->withdraw(4500);

    cout << endl;

    acc = &c;
    acc->printStatement();
    acc->withdraw(500);

    cout << endl;

    acc = &f;
    acc->printStatement();
    acc->calculateInterest();
    acc->withdraw(1000);

    return 0;
}