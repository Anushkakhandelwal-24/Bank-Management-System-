#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>   // remove(), rename()
using namespace std;

const char* FILE_NAME = "accounts.dat";
const char* TEMP_FILE = "temp.dat";

// ---------- Account class ----------
class Account {
    int accNo;
    char name[50];
    int pin;
    double balance;

public:
    void create(int no) {
        accNo = no;
        cin.ignore(10000, '\n');
        cout << "Enter account holder name: ";
        cin.getline(name, 50);

        do {
            cout << "Set a 4-digit PIN: ";
            cin >> pin;
            if (pin < 1000 || pin > 9999)
                cout << "PIN must be exactly 4 digits.\n";
        } while (pin < 1000 || pin > 9999);

        do {
            cout << "Enter initial deposit (minimum 500): ";
            cin >> balance;
            if (balance < 500)
                cout << "Minimum opening balance is 500.\n";
        } while (balance < 500);
    }

    void deposit(double amt) { balance += amt; }

    bool withdraw(double amt) {
        if (amt > balance) return false;
        balance -= amt;
        return true;
    }

    int getAccNo() const { return accNo; }
    int getPin() const { return pin; }
    double getBalance() const { return balance; }

    void show() const {
        cout << left << setw(12) << accNo
             << setw(25) << name
             << fixed << setprecision(2) << balance << "\n";
    }

    void showDetails() const {
        cout << "\nAccount No : " << accNo
             << "\nName       : " << name
             << "\nBalance    : " << fixed << setprecision(2) << balance << "\n";
    }
};

// ---------- Helper functions ----------
bool accountExists(int no) {
    ifstream in(FILE_NAME, ios::binary);
    Account a;
    while (in.read(reinterpret_cast<char*>(&a), sizeof(a))) {
        if (a.getAccNo() == no) return true;
    }
    return false;
}

// ---------- Feature 1: Create account ----------
void createAccount() {
    int no;
    cout << "Enter new account number: ";
    cin >> no;

    if (accountExists(no)) {
        cout << "This account number already exists!\n";
        return;
    }

    Account a;
    a.create(no);

    ofstream out(FILE_NAME, ios::binary | ios::app);
    out.write(reinterpret_cast<char*>(&a), sizeof(a));
    cout << "\nAccount created successfully!\n";
}

// ---------- Features 2 and 3: Deposit / Withdraw ----------
void transaction(bool isDeposit) {
    int no, pin;
    double amt;

    cout << "Enter account number: ";
    cin >> no;

    fstream f(FILE_NAME, ios::in | ios::out | ios::binary);
    if (!f) {
        cout << "No accounts found.\n";
        return;
    }

    Account a;
    while (f.read(reinterpret_cast<char*>(&a), sizeof(a))) {
        if (a.getAccNo() == no) {
            cout << "Enter PIN: ";
            cin >> pin;
            if (pin != a.getPin()) {
                cout << "Wrong PIN! Transaction cancelled.\n";
                return;
            }

            cout << "Enter amount: ";
            cin >> amt;
            if (amt <= 0) {
                cout << "Amount must be greater than 0.\n";
                return;
            }

            if (isDeposit) {
                a.deposit(amt);
            } else if (!a.withdraw(amt)) {
                cout << "Insufficient balance!\n";
                return;
            }

            // go back one record and overwrite it
            f.seekp(-static_cast<int>(sizeof(a)), ios::cur);
            f.write(reinterpret_cast<char*>(&a), sizeof(a));

            cout << (isDeposit ? "Deposit" : "Withdrawal") << " successful!\n";
            cout << "New balance: " << fixed << setprecision(2) << a.getBalance() << "\n";
            return;
        }
    }
    cout << "Account not found.\n";
}

// ---------- Feature 4: Check balance ----------
void checkBalance() {
    int no, pin;
    cout << "Enter account number: ";
    cin >> no;

    ifstream in(FILE_NAME, ios::binary);
    Account a;
    while (in.read(reinterpret_cast<char*>(&a), sizeof(a))) {
        if (a.getAccNo() == no) {
            cout << "Enter PIN: ";
            cin >> pin;
            if (pin == a.getPin())
                a.showDetails();
            else
                cout << "Wrong PIN!\n";
            return;
        }
    }
    cout << "Account not found.\n";
}

// ---------- Feature 5: Display all accounts ----------
void displayAll() {
    ifstream in(FILE_NAME, ios::binary);
    Account a;
    bool found = false;

    cout << "\n" << left << setw(12) << "Acc No"
         << setw(25) << "Name" << "Balance\n";
    cout << "------------------------------------------------\n";

    while (in.read(reinterpret_cast<char*>(&a), sizeof(a))) {
        a.show();
        found = true;
    }
    if (!found) cout << "No accounts to display.\n";
}

// ---------- Feature 6: Delete account ----------
void deleteAccount() {
    int no, pin;
    cout << "Enter account number to delete: ";
    cin >> no;

    ifstream in(FILE_NAME, ios::binary);
    ofstream out(TEMP_FILE, ios::binary);
    Account a;
    bool deleted = false;

    while (in.read(reinterpret_cast<char*>(&a), sizeof(a))) {
        if (a.getAccNo() == no) {
            cout << "Enter PIN: ";
            cin >> pin;
            if (pin == a.getPin()) {
                deleted = true;              // skip writing = delete
                continue;
            }
            cout << "Wrong PIN! Account not deleted.\n";
        }
        out.write(reinterpret_cast<char*>(&a), sizeof(a));
    }
    in.close();
    out.close();

    remove(FILE_NAME);
    rename(TEMP_FILE, FILE_NAME);

    if (deleted) cout << "Account deleted successfully.\n";
}

// ---------- Main menu ----------
int main() {
    int choice;
    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Delete Account\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {          // user typed a letter instead of a number
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: createAccount();    break;
            case 2: transaction(true);  break;
            case 3: transaction(false); break;
            case 4: checkBalance();     break;
            case 5: displayAll();       break;
            case 6: deleteAccount();    break;
            case 7: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 7);

    return 0;
}