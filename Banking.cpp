
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string details;

    Transaction(string t, double a, string d) : type(t), amount(a), details(d) {}
};

class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNum) : accountNumber(accNum), balance(0.0) {}

    void deposit(double amount) {
        balance += amount;
        history.emplace_back("Deposit", amount, "Deposited to account");
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance.\n";
            return false;
        }
        balance -= amount;
        history.emplace_back("Withdrawal", amount, "Withdrawn from account");
        return true;
    }

    bool transfer(Account& toAccount, double amount) {
        if (withdraw(amount)) {
            toAccount.deposit(amount);
            history.emplace_back("Transfer", amount, "Transferred to account " + to_string(toAccount.getAccountNumber()));
            return true;
        }
        return false;
    }

    void showTransactions() const {
        cout << "Transaction History:\n";
        for (const auto& t : history) {
            cout << t.type << ": " << t.amount << " (" << t.details << ")\n";
        }
    }

    void showBalance() const {
        cout << "Account Number: " << accountNumber << "\nBalance: " << balance << "\n";
    }

    int getAccountNumber() const {
        return accountNumber;
    }
};

class Customer {
private:
    string name;
    int customerId;
    Account account;

public:
    Customer(string n, int id) : name(n), customerId(id), account(id + 1000) {}

    void deposit(double amount) {
        account.deposit(amount);
    }

    void withdraw(double amount) {
        account.withdraw(amount);
    }

    void transferTo(Customer& other, double amount) {
        account.transfer(other.account, amount);
    }

    void showAccountInfo() const {
        cout << "Customer: " << name << " (ID: " << customerId << ")\n";
        account.showBalance();
        account.showTransactions();
    }
};

int main() {
    Customer alice("Alice", 1);
    Customer bob("Bob", 2);

    alice.deposit(1000);
    alice.withdraw(200);
    alice.transferTo(bob, 300);

    cout << "\n--- Alice's Account ---\n";
    alice.showAccountInfo();

    cout << "\n--- Bob's Account ---\n";
    bob.showAccountInfo();

    return 0;
}

