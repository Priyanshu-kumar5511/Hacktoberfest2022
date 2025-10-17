#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Bank {
protected:
    string accountName;
    double balance;
public:
    Bank() : accountName(""), balance(0.0) {}
    Bank(const string& name, double bal) : accountName(name), balance(bal) {}
    virtual ~Bank() {}
};

class Account : public Bank {
    const string filename = "Bank.txt";

public:
    Account(const string& accountName, double balance) {
        this->accountName = accountName;
        this->balance = balance;
    }

    double getBalance() const {
        return balance;
    }

    void Deposit(double depositAmount) {
        if (depositAmount > 0.0) {
            balance += depositAmount;
            Log("Deposited $" + to_string(depositAmount) + " in " + accountName + "'s account. New balance: $" + to_string(getBalance()));
        }
    }

    void Withdraw(double withdrawal) {
        if (withdrawal > balance) {
            cout << "Withdrawal amount exceeded account balance!" << endl;
        } else {
            balance -= withdrawal;
            Log("Withdrew $" + to_string(withdrawal) + " from " + accountName + "'s account. New balance: $" + to_string(balance));
        }
    }

private:
    void Log(const string& logData) {
        // Read existing data first
        ifstream infile(filename);
        string existingData((istreambuf_iterator<char>(infile)), istreambuf_iterator<char>());
        infile.close();

        // Write combined data back
        ofstream outfile(filename);
        if (!outfile) {
            cerr << "Error accessing file!" << endl;
            return;
        }
        outfile << existingData << logData << endl;
        outfile.close();
    }
};
