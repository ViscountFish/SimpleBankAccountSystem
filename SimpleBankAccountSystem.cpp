#include <iostream>
#include <string>
using namespace std;

// Base class
class BankAccount {
public:
    string accountNumber;
    string ownerName;
    double balance;

    void deposit(double amount) {
        balance = balance + amount;
    }

    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance = balance - amount;
        }
        else {
            cout << "Not enough money!" << endl;
        }
    }

    virtual void showBalance() {
        cout << "Account: " << accountNumber
            << " | Owner: " << ownerName
            << " | Balance: " << balance << endl;
    }
};

// SavingsAccount
class SavingsAccount : public BankAccount {
public:
    double interestRate;

    void addInterest() {
        double interest = balance * interestRate;
        balance = balance + interest;
        cout << "Interest added: " << interest << endl;
    }

    void showBalance() override {
        cout << "[Savings] " << ownerName
            << " | Balance: " << balance
            << " | Rate: " << interestRate * 100 << "%" << endl;
    }
};

// CheckingAccount
class CheckingAccount : public BankAccount {
public:
    double overdraftLimit;

    void withdraw(double amount) override {
        if (balance - amount >= -overdraftLimit) {
            balance = balance - amount;
        }
        else {
            cout << "Overdraft limit reached!" << endl;
        }
    }

    void showBalance() override {
        cout << "[Checking] " << ownerName
            << " | Balance: " << balance
            << " | Overdraft: " << overdraftLimit << endl;
    }
};

int main() {
    SavingsAccount s;
    s.accountNumber = "111";
    s.ownerName = "Bob";
    s.balance = 1000;
    s.interestRate = 0.05;

    CheckingAccount c;
    c.accountNumber = "222";
    c.ownerName = "Carol";
    c.balance = 500;
    c.overdraftLimit = 200;

    BankAccount* accounts[2];
    accounts[0] = &s;
    accounts[1] = &c;

    for (int i = 0; i < 2; i++) {
        accounts[i]->showBalance();
        accounts[i]->deposit(100);
        accounts[i]->withdraw(200);
        accounts[i]->showBalance();
    }

    s.addInterest();
    s.showBalance();

    return 0;
}

