#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

// Represents a single bank account
class Account {
private:
    int accountNumber;
    std::string ownerName;
    double balance;

public:
    // Constructor to initialize an account
    Account(int accNum, std::string name, double initialBalance) {
        accountNumber = accNum;
        ownerName = name;
        balance = initialBalance;
    }

    // --- Getters ---
    int getAccountNumber() const { return accountNumber; }
    std::string getOwnerName() const { return ownerName; }
    double getBalance() const { return balance; }

    // --- Public Methods ---
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "Deposit successful. New balance: $" << balance << std::endl;
        } else {
            std::cout << "Invalid deposit amount." << std::endl;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            std::cout << "Withdrawal successful. New balance: $" << balance << std::endl;
        } else {
            std::cout << "Invalid withdrawal amount or insufficient funds." << std::endl;
        }
    }

    void display() const {
        std::cout << "Account Number: " << accountNumber
                  << "\nOwner Name: " << ownerName
                  << "\nBalance: $" << balance << std::endl;
    }
};

// --- Function Prototypes for File I/O ---
void saveAccounts(const std::vector<Account>& accounts);
void loadAccounts(std::vector<Account>& accounts);

int main() {
    std::vector<Account> accounts;
    loadAccounts(accounts); // Load existing accounts from file

    int choice;
    do {
        // Main Menu
        std::cout << "\n--- Bank Management System ---\n";
        std::cout << "1. Create New Account\n";
        std::cout << "2. Deposit Money\n";
        std::cout << "3. Withdraw Money\n";
        std::cout << "4. Display Account Details\n";
        std::cout << "5. Display All Accounts\n";
        std::cout << "6. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        // Input validation
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = 0; // Invalid choice
        }
// added comment
        switch (choice) {
            case 1: { // Create Account
                int accNum = 1000 + accounts.size(); // Simple way to generate a new account number
                std::string name;
                double initialDeposit;

                std::cout << "Enter owner name: ";
                std::cin.ignore(); // Clear the buffer
                std::getline(std::cin, name);
                std::cout << "Enter initial deposit: $";
                std::cin >> initialDeposit;

                accounts.emplace_back(accNum, name, initialDeposit);
                std::cout << "Account created successfully! Your account number is " << accNum << std::endl;
                break;
            }
            case 2: // Deposit
            case 3: // Withdraw
            case 4: { // Display specific account
                int accNum;
                std::cout << "Enter account number: ";
                std::cin >> accNum;

                bool found = false;
                for (auto& acc : accounts) {
                    if (acc.getAccountNumber() == accNum) {
                        if (choice == 2) {
                            double amount;
                            std::cout << "Enter deposit amount: $";
                            std::cin >> amount;
                            acc.deposit(amount);
                        } else if (choice == 3) {
                            double amount;
                            std::cout << "Enter withdrawal amount: $";
                            std::cin >> amount;
                            acc.withdraw(amount);
                        } else {
                            acc.display();
                        }
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 5: { // Display all accounts
                std::cout << "\n--- All Account Holders ---\n";
                for (const auto& acc : accounts) {
                    acc.display();
                    std::cout << "---------------------------\n";
                }
                break;
            }
            case 6: // Exit
                saveAccounts(accounts); // Save before exiting
                std::cout << "Thank you for using the Bank Management System!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

// Function to save all accounts to a file
void saveAccounts(const std::vector<Account>& accounts) {
    std::ofstream outFile("accounts.txt");
    if (!outFile) {
        std::cerr << "Error opening file for writing." << std::endl;
        return;
    }
    for (const auto& acc : accounts) {
        outFile << acc.getAccountNumber() << " " << acc.getOwnerName() << " " << acc.getBalance() << std::endl;
    }
    outFile.close();
}

// Function to load all accounts from a file
void loadAccounts(std::vector<Account>& accounts) {
    std::ifstream inFile("accounts.txt");
    if (!inFile) {
        // File might not exist on first run, which is okay.
        return;
    }

    int accNum;
    std::string name;
    double balance;
    while (inFile >> accNum >> name >> balance) {
        accounts.emplace_back(accNum, name, balance);
    }
    inFile.close();
}