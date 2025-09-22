//Dominik Moore
//MJC C++ Data Structure
//15 September 2025
//Using objecgts within projects
//This code will create a replica of a Banking system
//Not a full into depth banking system but will display to create an acoount
//deposit, withdraw, print, and compare money.
//practicing using overloading operators

#include <iostream>
#include <string>
#include <vector>

class BankAccount { //declare the object / class
private:                             //functions of the bank account/ the traits
    std::string* accountNumber;     //dynamic memory to justify Rule of Three
    std::string* accountHolderName;
    double balance;

public:
    // Default constructor
    //sets the "functions" of the "object"
    //the actions
    BankAccount() {
        accountNumber = new std::string("000000");  //new declared for manual ussage
        accountHolderName = new std::string("?");   //(dont leak)
        balance = 0.0;
    }

    // Parameterized constructor
    //sets to what is equal to what
    //same declaration of new as before
    BankAccount(const std::string& accNum, const std::string& name, double initialBalance) {
        accountNumber = new std::string(accNum);
        accountHolderName = new std::string(name);
        balance = initialBalance;
    }

    // Copy constructor
    //so they dont get mixed up
    BankAccount(const BankAccount& other) {
        accountNumber = new std::string(*other.accountNumber);
        accountHolderName = new std::string(*other.accountHolderName);
        balance = other.balance;
    }

    // Copy assignment operator
    // again same thing
    BankAccount& operator=(const BankAccount& other) {
        if (this != &other) {
            delete accountNumber;
            delete accountHolderName;
            accountNumber = new std::string(*other.accountNumber);
            accountHolderName = new std::string(*other.accountHolderName);
            balance = other.balance;
        }
        return *this;
    }           //keeps each part of the data seperate so it doesnt delete old data

    // Destructor
    ~BankAccount() {
        delete accountNumber;       //free space from before
        delete accountHolderName;   //same thing
    }

    // GoGetters
    std::string getAccountNumber() const { return *accountNumber; }
    std::string getAccountHolderName() const { return *accountHolderName; }
    double getBalance() const { return balance; }

    // Mutators
    void setAccountHolderName(const std::string& newName) {
        *accountHolderName = newName;       //gets the pointer data
    }

    // Deposit & Withdraw
    void deposit(double amount) { *this += amount; } //returns this data not others, (so it dont tget mixed up)
    void withdraw(double amount) { *this -= amount; }

    // Operator Overloading
    BankAccount& operator+=(double amount) {
        if (amount > 0) {
            balance += amount;
        } else {
            std::cout << "Deposit must be positive.\n";
        }
        return *this;       //returns money to this acct
    }

    BankAccount& operator-=(double amount) {
        if (amount <= 0) {
            std::cout << "Withdrawal must be positive.\n";
        } else if (amount > balance) {
            std::cout << "Insufficient funds.\n";
        } else {
            balance -= amount;
        }
        return *this;       //withdraws money from this acct
    }

    bool operator==(const BankAccount& other) const { return balance == other.balance;
    }

    bool operator<(const BankAccount& other) const {
        return balance < other.balance;
    }

    bool operator>(const BankAccount& other) const {
        return balance > other.balance;
    }
    //thes check and compare balances

    // Static Utility Functions
    static void printAccount(const BankAccount& account) {
        std::cout << "Account Number: " << account.getAccountNumber()
                  << "\nHolder: " << account.getAccountHolderName()
                  << "\nBalance: $" << account.getBalance() << "\n";
    }
    //these print the details, kinda acts like a string in a way but can call the data in a sense

    static BankAccount createAccountFromInput() {
        std::string accNum, holder;
        double initialBalance;
        std::cout << "Enter Account Number: ";
        std::cin >> accNum;
        std::cin.ignore();
        std::cout << "Enter Account Holder Name: ";
        std::getline(std::cin, holder);
        std::cout << "Enter Initial Balance: ";
        std::cin >> initialBalance;
        return BankAccount(accNum, holder, initialBalance);
    }
};

//main
int main() {        //same code as last week accept added compare and print
    std::vector<BankAccount> accounts;
    int input;

    do {
        std::cout << "\n*********** DPZ BANKING ***********\n";
        std::cout << "1. Create an Account" << std::endl;
        std::cout << "2. Deposit" << std::endl;
        std::cout << "3. Withdraw" << std::endl;
        std::cout << "4. Compare Accounts" << std::endl;
        std::cout << "5. Print Accounts" << std::endl;
        std::cout << "6. Exit" << std::endl;
        std::cout << "Please Pick an Option: ";
        std::cin >> input;

        switch (input) {
            case 1: {
                BankAccount newAcc = BankAccount::createAccountFromInput();
                accounts.push_back(newAcc);
                std::cout << "Account successfully created!" << std::endl;
                break;
            }
            case 2: {
                if (accounts.empty()) {
                    std::cout << "No accounts exist." << std::endl;
                    break;
                }
                std::string accNum;
                double amount;
                std::cout << "Enter Account Number: ";
                std::cin >> accNum;

                bool found = false;
                for (auto& acc : accounts) {
                    if (acc.getAccountNumber() == accNum) {
                        std::cout << "Enter Amount to Deposit: ";
                        std::cin >> amount;
                        acc += amount;
                        BankAccount::printAccount(acc);
                        found = true;
                        break;
                    }
                }
                if (!found) std::cout << "Account not found." << std::endl;
                break;
            }
            case 3: {
                if (accounts.empty()) {
                    std::cout << "No accounts exist." << std::endl;
                    break;
                }
                std::string accNum;
                double amount;
                std::cout << "Enter Account Number: ";
                std::cin >> accNum;

                bool found = false;
                for (auto& acc : accounts) {
                    if (acc.getAccountNumber() == accNum) {
                        std::cout << "Enter Amount to Withdraw: ";
                        std::cin >> amount;
                        acc -= amount;
                        BankAccount::printAccount(acc);
                        found = true;
                        break;
                    }
                }
                if (!found) std::cout << "Account not found.\n";
                break;
            }
            case 4: {       //compare accts
                if (accounts.size() < 2) {
                    std::cout << "Need at least 2 accounts to compare.\n";
                    break;
                }
                std::string acc1, acc2;
                std::cout << "Enter first Account Number: ";
                std::cin >> acc1;
                std::cout << "Enter second Account Number: ";
                std::cin >> acc2;

                BankAccount *a1 = nullptr, *a2 = nullptr;
                for (auto& acc : accounts) {
                    if (acc.getAccountNumber() == acc1) a1 = &acc;
                    if (acc.getAccountNumber() == acc2) a2 = &acc;
                }
                if (a1 && a2) {
                    if (*a1 == *a2) {
                        std::cout << "Accounts are the same." << std::endl;
                    } else if (*a1 > *a2) {
                        std::cout << "First account has more mula." << std::endl;
                    } else if (*a1 < *a2) {
                        std::cout << "Second account has more mula." << std::endl;
                    }
                } else {
                    std::cout << "No acct found." << std::endl;
                }
                break;
            }
            case 5: {       //prints acct
                for (const auto& acc : accounts) {
                    BankAccount::printAccount(acc);
                    std::cout << "-------------------\n";
                }
                break;
            }
            case 6:
                std::cout << "Exiting DPZ Banking. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid input.\n";
        }
    } while (input != 6);

    return 0;
}
