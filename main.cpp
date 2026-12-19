#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdlib>
#include <cstddef>

using namespace std;

class Account {
private:
    int number;
    string holder;
    int pin;
    double balance;

public:
    Account(int n, const string &h, int p, double b)
        : number(n), holder(h), pin(p), balance(b) {}

    int getNumber() const { return number; }
    const string &getHolder() const { return holder; }
    double getBalance() const { return balance; }
    bool checkPin(int p) const { return pin == p; }

    void deposit(double amount) { balance += amount; }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    string toLine() const {
        ostringstream out;
        out << number << ',' << holder << ',' << pin << ',' << fixed
            << setprecision(2) << balance;
        return out.str();
    }
};

bool parseInt(const string &text, int &result) {
    istringstream in(text);
    return !(in >> result).fail();
}

bool parseDouble(const string &text, double &result) {
    istringstream in(text);
    return !(in >> result).fail();
}

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

double readDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid amount.\n";
    }
}

string readLine(const string &prompt) {
    string text;
    cout << prompt;
    if (!getline(cin, text)) exit(0);
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == ',') text[i] = ' ';
    }
    return text;
}

class Bank {
private:
    vector<Account> accounts;
    string fileName;
    int nextNumber;

    void load() {
        ifstream in(fileName.c_str());
        if (!in) return;
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string numberPart, name, pinPart, balancePart;
            getline(ss, numberPart, ',');
            getline(ss, name, ',');
            getline(ss, pinPart, ',');
            getline(ss, balancePart, ',');

            int number, pin;
            double balance;
            if (!parseInt(numberPart, number) || !parseInt(pinPart, pin) ||
                !parseDouble(balancePart, balance)) {
                continue;
            }
            accounts.push_back(Account(number, name, pin, balance));
            if (number >= nextNumber) nextNumber = number + 1;
        }
    }

    void save() const {
        ofstream out(fileName.c_str());
        for (size_t i = 0; i < accounts.size(); i++) {
            out << accounts[i].toLine() << '\n';
        }
    }

    Account *find(int number) {
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getNumber() == number) return &accounts[i];
        }
        return NULL;
    }

    Account *login(const string &label) {
        int number = readInt(label + " account number: ");
        Account *acc = find(number);
        if (!acc) {
            cout << "Account not found.\n";
            return NULL;
        }
        int pin = readInt("PIN: ");
        if (!acc->checkPin(pin)) {
            cout << "Incorrect PIN.\n";
            return NULL;
        }
        return acc;
    }

public:
    Bank() : fileName("accounts.txt"), nextNumber(1001) { load(); }

    void openAccount() {
        string name = readLine("Account holder name: ");
        int pin = readInt("Set a 4-digit PIN: ");
        if (pin < 1000 || pin > 9999) {
            cout << "PIN must be exactly 4 digits.\n";
            return;
        }
        double initial = readDouble("Initial deposit: ");
        if (initial < 0) {
            cout << "Initial deposit cannot be negative.\n";
            return;
        }
        accounts.push_back(Account(nextNumber, name, pin, initial));
        cout << "Account created. Your account number is " << nextNumber << "\n";
        nextNumber++;
        save();
    }

    void deposit() {
        int number = readInt("Account number: ");
        Account *acc = find(number);
        if (!acc) {
            cout << "Account not found.\n";
            return;
        }
        double amount = readDouble("Amount to deposit: ");
        if (amount <= 0) {
            cout << "Amount must be greater than zero.\n";
            return;
        }
        acc->deposit(amount);
        save();
        cout << "Deposit successful. New balance: " << fixed
             << setprecision(2) << acc->getBalance() << "\n";
    }

    void withdraw() {
        Account *acc = login("Your");
        if (!acc) return;
        double amount = readDouble("Amount to withdraw: ");
        if (!acc->withdraw(amount)) {
            cout << "Withdrawal failed. Check the amount and your balance.\n";
            return;
        }
        save();
        cout << "Withdrawal successful. New balance: " << fixed
             << setprecision(2) << acc->getBalance() << "\n";
    }

    void transfer() {
        Account *from = login("Your");
        if (!from) return;
        int toNumber = readInt("Receiver account number: ");
        Account *to = find(toNumber);
        if (!to) {
            cout << "Receiver account not found.\n";
            return;
        }
        if (to == from) {
            cout << "You cannot transfer to the same account.\n";
            return;
        }
        double amount = readDouble("Amount to transfer: ");
        if (!from->withdraw(amount)) {
            cout << "Transfer failed. Check the amount and your balance.\n";
            return;
        }
        to->deposit(amount);
        save();
        cout << "Transferred " << fixed << setprecision(2) << amount
             << " to " << to->getHolder() << ".\n";
    }

    void checkBalance() {
        Account *acc = login("Your");
        if (!acc) return;
        cout << "Holder: " << acc->getHolder() << "\n"
             << "Balance: " << fixed << setprecision(2)
             << acc->getBalance() << "\n";
    }

    void listAccounts() const {
        if (accounts.empty()) {
            cout << "No accounts yet.\n";
            return;
        }
        cout << left << setw(12) << "Account" << setw(24) << "Holder"
             << "Balance\n" << string(46, '-') << "\n";
        for (size_t i = 0; i < accounts.size(); i++) {
            cout << left << setw(12) << accounts[i].getNumber() << setw(24)
                 << accounts[i].getHolder() << fixed << setprecision(2)
                 << accounts[i].getBalance() << "\n";
        }
    }
};

void showMenu() {
    cout << "\n===== Bank Account System =====\n"
         << "1. Open new account\n"
         << "2. Deposit\n"
         << "3. Withdraw\n"
         << "4. Transfer\n"
         << "5. Check balance\n"
         << "6. List all accounts\n"
         << "0. Exit\n";
}

int main() {
    Bank bank;
    int choice;
    do {
        showMenu();
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: bank.openAccount(); break;
            case 2: bank.deposit(); break;
            case 3: bank.withdraw(); break;
            case 4: bank.transfer(); break;
            case 5: bank.checkBalance(); break;
            case 6: bank.listAccounts(); break;
            case 0: cout << "Thank you for banking with us.\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
    return 0;
}
