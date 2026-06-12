#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;
    
    Account() {}
    Account(int a, string n, double b) : accNo(a), name(n), balance(b) {}
};

class Bank {
private:
    vector<Account> accounts;
    
public:
    Bank() {
        loadAccounts();
    }
    
    void loadAccounts() {
        ifstream f("accounts.txt");
        int acc;
        string name;
        double bal;
        char comma;
        
        while (f >> acc >> comma) {
            getline(f, name, ',');
            f >> bal;
            f.ignore();
            accounts.push_back(Account(acc, name, bal));
        }
        f.close();
    }
    
    void saveAccounts() {
        ofstream f("accounts.txt");
        for (auto &a : accounts) {
            f << a.accNo << "," << a.name << "," << a.balance << "\n";
        }
        f.close();
    }
    
    void createAccount() {
        Account acc;
        cout << "Account No: ";
        cin >> acc.accNo;
        cin.ignore();
        cout << "Name: ";
        getline(cin, acc.name);
        cout << "Initial Balance: ";
        cin >> acc.balance;
        
        accounts.push_back(acc);
        saveAccounts();
        cout << "Account created!\n";
    }
    
    Account* findAccount(int accNo) {
        for (auto &a : accounts) {
            if (a.accNo == accNo) return &a;
        }
        return NULL;
    }
    
    void deposit(int accNo, double amount) {
        Account *acc = findAccount(accNo);
        if (!acc) {
            cout << "Account not found!\n";
            return;
        }
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }
        acc->balance += amount;
        saveAccounts();
        cout << "Deposited " << amount << ". New balance: " << acc->balance << "\n";
    }
    
    void withdraw(int accNo, double amount) {
        Account *acc = findAccount(accNo);
        if (!acc) {
            cout << "Account not found!\n";
            return;
        }
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }
        if (acc->balance < amount) {
            cout << "Insufficient balance!\n";
            return;
        }
        acc->balance -= amount;
        saveAccounts();
        cout << "Withdrawn " << amount << ". New balance: " << acc->balance << "\n";
    }
    
    void checkBalance(int accNo) {
        Account *acc = findAccount(accNo);
        if (!acc) {
            cout << "Account not found!\n";
            return;
        }
        cout << "Account: " << acc->accNo << "\nName: " << acc->name 
             << "\nBalance: " << acc->balance << "\n";
    }
    
    void displayAll() {
        if (accounts.empty()) {
            cout << "No accounts!\n";
            return;
        }
        for (auto &a : accounts) {
            cout << a.accNo << " | " << a.name << " | " << a.balance << "\n";
        }
    }
    
    void deleteAccount(int accNo) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].accNo == accNo) {
                accounts.erase(accounts.begin() + i);
                saveAccounts();
                cout << "Account deleted!\n";
                return;
            }
        }
        cout << "Account not found!\n";
    }
};

int main() {
    Bank bank;
    int choice, accNo;
    double amount;
    
    cout << "Bank Management System\n";
    
    while (true) {
        cout << "\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Check Balance\n";
        cout << "5. Display All\n6. Delete Account\n7. Exit\nChoice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                bank.createAccount();
                break;
            case 2:
                cout << "Account No: ";
                cin >> accNo;
                cout << "Amount: ";
                cin >> amount;
                bank.deposit(accNo, amount);
                break;
            case 3:
                cout << "Account No: ";
                cin >> accNo;
                cout << "Amount: ";
                cin >> amount;
                bank.withdraw(accNo, amount);
                break;
            case 4:
                cout << "Account No: ";
                cin >> accNo;
                bank.checkBalance(accNo);
                break;
            case 5:
                bank.displayAll();
                break;
            case 6:
                cout << "Account No: ";
                cin >> accNo;
                bank.deleteAccount(accNo);
                break;
            case 7:
                return 0;
            default:
                cout << "Invalid!\n";
        }
    }
    return 0;
}