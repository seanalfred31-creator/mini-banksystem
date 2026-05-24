#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// ============================================
// Forward Declarations
// ============================================
class Customer;
class Account;
class Transaction;
class Bank;

// ============================================
// Utility Functions
// ============================================
string getCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << setw(2) << setfill('0') << ltm->tm_mday << "/"
       << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "/"
       << (1900 + ltm->tm_year) << " "
       << setw(2) << setfill('0') << ltm->tm_hour << ":"
       << setw(2) << setfill('0') << ltm->tm_min << ":"
       << setw(2) << setfill('0') << ltm->tm_sec;
    return ss.str();
}

string generateAccountNumber() {
    static int counter = 1000;
    stringstream ss;
    ss << "ACC" << (counter++);
    return ss.str();
}

string generateTransactionID() {
    static int counter = 1;
    stringstream ss;
    ss << "TXN" << setw(6) << setfill('0') << (counter++);
    return ss.str();
}

string generateCustomerID() {
    static int counter = 100;
    stringstream ss;
    ss << "CUST" << (counter++);
    return ss.str();
}

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
    cin.get();
}

// ============================================
// CLASS: Transaction
// ============================================
class Transaction {
private:
    string transactionID;
    string accountNumber;
    string transactionType;  // DEPOSIT, WITHDRAW, TRANSFER, TRANSFER_IN
    double amount;
    double balanceAfter;
    string dateTime;
    string description;
    string relatedAccount;   // For transfers

public:
    Transaction() {}

    Transaction(string accNum, string type, double amt, double balAfter, string desc, string relAcc = "") {
        transactionID = generateTransactionID();
        accountNumber = accNum;
        transactionType = type;
        amount = amt;
        balanceAfter = balAfter;
        dateTime = getCurrentDateTime();
        description = desc;
        relatedAccount = relAcc;
    }

    // Getters
    string getTransactionID() const { return transactionID; }
    string getAccountNumber() const { return accountNumber; }
    string getTransactionType() const { return transactionType; }
    double getAmount() const { return amount; }
    double getBalanceAfter() const { return balanceAfter; }
    string getDateTime() const { return dateTime; }
    string getDescription() const { return description; }
    string getRelatedAccount() const { return relatedAccount; }

    // Display transaction details
    void display() const {
        cout << "+-----------------------------------------+" << endl;
        cout << "¦  TRANSACTION DETAILS                    ¦" << endl;
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Transaction ID: " << left << setw(28) << transactionID << "¦" << endl;
        cout << "¦ Account No:    " << setw(28) << accountNumber << "¦" << endl;
        cout << "¦ Type:          " << setw(28) << transactionType << "¦" << endl;
        cout << "¦ Amount:        $" << setw(27) << fixed << setprecision(2) << amount << "¦" << endl;
        cout << "¦ Balance After: $" << setw(27) << balanceAfter << "¦" << endl;
        cout << "¦ Date & Time:   " << setw(28) << dateTime << "¦" << endl;
        cout << "¦ Description:   " << setw(28) << description << "¦" << endl;
        if (!relatedAccount.empty()) {
            cout << "¦ Related Acc:   " << setw(28) << relatedAccount << "¦" << endl;
        }
        cout << "+-----------------------------------------+" << endl;
    }
};

// ============================================
// CLASS: Account
// ============================================
class Account {
private:
    string accountNumber;
    string customerID;
    string accountType;     // SAVINGS, CURRENT, FIXED_DEPOSIT
    double balance;
    double interestRate;
    string dateOpened;
    string status;          // ACTIVE, FROZEN, CLOSED
    vector<Transaction> transactions;
    double minimumBalance;
    double overdraftLimit;

public:
    Account() {}

    Account(string custID, string accType, double initialDeposit) {
        accountNumber = generateAccountNumber();
        customerID = custID;
        accountType = accType;
        balance = initialDeposit;
        dateOpened = getCurrentDateTime();
        status = "ACTIVE";

        // Set account-specific parameters
        if (accType == "SAVINGS") {
            interestRate = 3.5;
            minimumBalance = 500.0;
            overdraftLimit = 0.0;
        } else if (accType == "CURRENT") {
            interestRate = 0.0;
            minimumBalance = 1000.0;
            overdraftLimit = 5000.0;
        } else if (accType == "FIXED_DEPOSIT") {
            interestRate = 7.5;
            minimumBalance = 10000.0;
            overdraftLimit = 0.0;
        }

        // Record initial deposit as first transaction
        recordTransaction("DEPOSIT", initialDeposit, initialDeposit, "Initial Deposit");
    }

    // Getters
    string getAccountNumber() const { return accountNumber; }
    string getCustomerID() const { return customerID; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }
    double getInterestRate() const { return interestRate; }
    string getDateOpened() const { return dateOpened; }
    string getStatus() const { return status; }
    double getMinimumBalance() const { return minimumBalance; }
    double getOverdraftLimit() const { return overdraftLimit; }

    // Setters
    void setStatus(string newStatus) { status = newStatus; }

    // Record a transaction
    void recordTransaction(string type, double amount, double balanceAfter, string desc, string relAcc = "") {
        Transaction txn(accountNumber, type, amount, balanceAfter, desc, relAcc);
        transactions.push_back(txn);
    }

    // Deposit money
    bool deposit(double amount, string description = "Cash Deposit") {
        if (amount <= 0) {
            cout << "Error: Invalid deposit amount!" << endl;
            return false;
        }
        balance += amount;
        recordTransaction("DEPOSIT", amount, balance, description);
        return true;
    }

    // Withdraw money
    bool withdraw(double amount, string description = "Cash Withdrawal") {
        if (amount <= 0) {
            cout << "Error: Invalid withdrawal amount!" << endl;
            return false;
        }
        double availableBalance = balance + overdraftLimit;
        if (amount > availableBalance) {
            cout << "Error: Insufficient funds! Available: $" << fixed << setprecision(2) << availableBalance << endl;
            return false;
        }
        if (accountType == "SAVINGS" && (balance - amount) < minimumBalance) {
            cout << "Warning: Withdrawal will bring balance below minimum required ($" 
                 << minimumBalance << ")" << endl;
            char confirm;
            cout << "Continue? (y/n): ";
            cin >> confirm;
            if (confirm != 'y' && confirm != 'Y') {
                return false;
            }
        }
        balance -= amount;
        recordTransaction("WITHDRAW", amount, balance, description);
        return true;
    }

    // Transfer money to another account
    bool transferTo(Account& recipient, double amount, string description = "Fund Transfer") {
        if (amount <= 0) {
            cout << "Error: Invalid transfer amount!" << endl;
            return false;
        }
        double availableBalance = balance + overdraftLimit;
        if (amount > availableBalance) {
            cout << "Error: Insufficient funds for transfer!" << endl;
            return false;
        }

        // Deduct from sender
        balance -= amount;
        recordTransaction("TRANSFER", amount, balance, description, recipient.getAccountNumber());

        // Add to recipient
        recipient.balance += amount;
        recipient.recordTransaction("TRANSFER_IN", amount, recipient.balance, 
                                   "Transfer from " + accountNumber, accountNumber);

        return true;
    }

    // Display account details
    void displayAccountDetails() const {
        cout << "+-----------------------------------------+" << endl;
        cout << "¦  ACCOUNT DETAILS                        ¦" << endl;
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Account Number: " << left << setw(27) << accountNumber << "¦" << endl;
        cout << "¦ Customer ID:    " << setw(27) << customerID << "¦" << endl;
        cout << "¦ Account Type:   " << setw(27) << accountType << "¦" << endl;
        cout << "¦ Balance:        $" << setw(26) << fixed << setprecision(2) << balance << "¦" << endl;
        cout << "¦ Interest Rate:  " << setw(26) << interestRate << "%" << "¦" << endl;
        cout << "¦ Min. Balance:   $" << setw(26) << minimumBalance << "¦" << endl;
        cout << "¦ Overdraft:      $" << setw(26) << overdraftLimit << "¦" << endl;
        cout << "¦ Date Opened:    " << setw(28) << dateOpened << "¦" << endl;
        cout << "¦ Status:         " << setw(28) << status << "¦" << endl;
        cout << "+-----------------------------------------+" << endl;
    }

    // Display mini statement (recent transactions)
    void displayMiniStatement(int limit = 5) const {
        cout << "\n+-----------------------------------------+" << endl;
        cout << "¦  MINI STATEMENT                         ¦" << endl;
        cout << "¦  Account: " << left << setw(31) << accountNumber << "¦" << endl;
        cout << "+-----------------------------------------¦" << endl;

        if (transactions.empty()) {
            cout << "¦ No transactions found.                  ¦" << endl;
        } else {
            int count = 0;
            for (int i = transactions.size() - 1; i >= 0 && count < limit; i--, count++) {
                const Transaction& txn = transactions[i];
                cout << "¦ " << txn.getDateTime() << endl;
                cout << "¦ " << left << setw(12) << txn.getTransactionType() 
                     << " $" << setw(10) << fixed << setprecision(2) << txn.getAmount()
                     << " Bal: $" << txn.getBalanceAfter() << endl;
                cout << "¦ " << txn.getDescription() << endl;
                if (i > 0 && count < limit - 1) {
                    cout << "¦ --------------------------------------- ¦" << endl;
                }
            }
        }
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Current Balance: $" << right << setw(25) << fixed << setprecision(2) << balance << " ¦" << endl;
        cout << "+-----------------------------------------+" << endl;
    }

    // Display full statement
    void displayFullStatement() const {
        cout << "\n+-----------------------------------------+" << endl;
        cout << "¦  FULL ACCOUNT STATEMENT                 ¦" << endl;
        cout << "¦  Account: " << left << setw(31) << accountNumber << "¦" << endl;
        cout << "+-----------------------------------------¦" << endl;

        if (transactions.empty()) {
            cout << "¦ No transactions found.                  ¦" << endl;
        } else {
            for (size_t i = 0; i < transactions.size(); i++) {
                transactions[i].display();
                if (i < transactions.size() - 1) {
                    cout << endl;
                }
            }
        }
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Current Balance: $" << right << setw(25) << fixed << setprecision(2) << balance << " ¦" << endl;
        cout << "+-----------------------------------------+" << endl;
    }

    // Calculate interest
    double calculateInterest() const {
        return (balance * interestRate) / 100.0;
    }

    // Apply interest
    void applyInterest() {
        double interest = calculateInterest();
        balance += interest;
        recordTransaction("INTEREST", interest, balance, "Annual Interest Credit");
    }
};

// ============================================
// CLASS: Customer
// ============================================
class Customer {
private:
    string customerID;
    string firstName;
    string lastName;
    string dateOfBirth;
    string phoneNumber;
    string email;
    string address;
    string dateRegistered;
    vector<string> accountNumbers;

public:
    Customer() {}

    Customer(string fname, string lname, string dob, string phone, string emailAddr, string addr) {
        customerID = generateCustomerID();
        firstName = fname;
        lastName = lname;
        dateOfBirth = dob;
        phoneNumber = phone;
        email = emailAddr;
        address = addr;
        dateRegistered = getCurrentDateTime();
    }

    // Getters
    string getCustomerID() const { return customerID; }
    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }
    string getFullName() const { return firstName + " " + lastName; }
    string getDateOfBirth() const { return dateOfBirth; }
    string getPhoneNumber() const { return phoneNumber; }
    string getEmail() const { return email; }
    string getAddress() const { return address; }
    string getDateRegistered() const { return dateRegistered; }
    vector<string> getAccountNumbers() const { return accountNumbers; }

    // Add account
    void addAccount(string accNum) {
        accountNumbers.push_back(accNum);
    }

    // Update customer info
    void updateInfo(string field, string value) {
        if (field == "phone") phoneNumber = value;
        else if (field == "email") email = value;
        else if (field == "address") address = value;
    }

    // Display customer details
    void displayCustomerDetails() const {
        cout << "+-----------------------------------------+" << endl;
        cout << "¦  CUSTOMER DETAILS                       ¦" << endl;
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Customer ID:   " << left << setw(28) << customerID << "¦" << endl;
        cout << "¦ Name:          " << setw(28) << getFullName() << "¦" << endl;
        cout << "¦ Date of Birth: " << setw(28) << dateOfBirth << "¦" << endl;
        cout << "¦ Phone:         " << setw(28) << phoneNumber << "¦" << endl;
        cout << "¦ Email:         " << setw(28) << email << "¦" << endl;
        cout << "¦ Address:       " << setw(28) << address << "¦" << endl;
        cout << "¦ Date Registered:" << setw(28) << dateRegistered << "¦" << endl;
        cout << "¦ Accounts:      " << setw(28) << accountNumbers.size() << "¦" << endl;
        cout << "+-----------------------------------------+" << endl;
    }

    // Display accounts summary
    void displayAccountsSummary() const {
        cout << "\nAccounts for " << getFullName() << ":" << endl;
        if (accountNumbers.empty()) {
            cout << "  No accounts found." << endl;
        } else {
            for (size_t i = 0; i < accountNumbers.size(); i++) {
                cout << "  " << (i + 1) << ". " << accountNumbers[i] << endl;
            }
        }
    }
};

// ============================================
// CLASS: Bank (Main Controller)
// ============================================
class Bank {
private:
    string bankName;
    string bankAddress;
    vector<Customer> customers;
    vector<Account> accounts;

    // Find customer by ID
    int findCustomerIndex(string custID) {
        for (size_t i = 0; i < customers.size(); i++) {
            if (customers[i].getCustomerID() == custID) {
                return i;
            }
        }
        return -1;
    }

    // Find account by number
    int findAccountIndex(string accNum) {
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNum) {
                return i;
            }
        }
        return -1;
    }

public:
    Bank(string name, string address) {
        bankName = name;
        bankAddress = address;
    }

    // ==================== CUSTOMER MANAGEMENT ====================

    void createCustomer() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "        CREATE NEW CUSTOMER             " << endl;
        cout << "========================================" << endl;

        string fname, lname, dob, phone, email, address;

        cout << "\nEnter First Name: ";
        cin >> fname;
        cout << "Enter Last Name: ";
        cin >> lname;
        cout << "Enter Date of Birth (DD/MM/YYYY): ";
        cin >> dob;
        cout << "Enter Phone Number: ";
        cin >> phone;
        cout << "Enter Email: ";
        cin >> email;
        cout << "Enter Address: ";
        cin.ignore();
        getline(cin, address);

        Customer newCustomer(fname, lname, dob, phone, email, address);
        customers.push_back(newCustomer);

        cout << "\n? Customer created successfully!" << endl;
        cout << "  Customer ID: " << newCustomer.getCustomerID() << endl;

        pauseScreen();
    }

    void viewCustomer() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         VIEW CUSTOMER DETAILS          " << endl;
        cout << "========================================" << endl;

        string custID;
        cout << "\nEnter Customer ID: ";
        cin >> custID;

        int index = findCustomerIndex(custID);
        if (index == -1) {
            cout << "\n? Customer not found!" << endl;
        } else {
            customers[index].displayCustomerDetails();
            customers[index].displayAccountsSummary();
        }

        pauseScreen();
    }

    void updateCustomer() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         UPDATE CUSTOMER INFO           " << endl;
        cout << "========================================" << endl;

        string custID;
        cout << "\nEnter Customer ID: ";
        cin >> custID;

        int index = findCustomerIndex(custID);
        if (index == -1) {
            cout << "\n? Customer not found!" << endl;
            pauseScreen();
            return;
        }

        cout << "\nCurrent Details:" << endl;
        customers[index].displayCustomerDetails();

        cout << "\nWhat would you like to update?" << endl;
        cout << "1. Phone Number" << endl;
        cout << "2. Email Address" << endl;
        cout << "3. Home Address" << endl;
        cout << "0. Cancel" << endl;
        cout << "\nChoice: ";

        int choice;
        cin >> choice;

        string newValue;
        switch (choice) {
            case 1:
                cout << "Enter new Phone Number: ";
                cin >> newValue;
                customers[index].updateInfo("phone", newValue);
                cout << "\n? Phone number updated!" << endl;
                break;
            case 2:
                cout << "Enter new Email: ";
                cin >> newValue;
                customers[index].updateInfo("email", newValue);
                cout << "\n? Email updated!" << endl;
                break;
            case 3:
                cout << "Enter new Address: ";
                cin.ignore();
                getline(cin, newValue);
                customers[index].updateInfo("address", newValue);
                cout << "\n? Address updated!" << endl;
                break;
            case 0:
                return;
            default:
                cout << "\n? Invalid choice!" << endl;
        }

        pauseScreen();
    }

    void listAllCustomers() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         ALL CUSTOMERS LIST             " << endl;
        cout << "========================================" << endl;

        if (customers.empty()) {
            cout << "\nNo customers registered yet." << endl;
        } else {
            cout << "\nTotal Customers: " << customers.size() << endl;
            cout << "----------------------------------------" << endl;
            for (size_t i = 0; i < customers.size(); i++) {
                cout << "\n" << (i + 1) << ". " << customers[i].getCustomerID() 
                     << " - " << customers[i].getFullName() << endl;
                cout << "   Phone: " << customers[i].getPhoneNumber() << endl;
                cout << "   Accounts: " << customers[i].getAccountNumbers().size() << endl;
            }
        }

        pauseScreen();
    }

    // ==================== ACCOUNT MANAGEMENT ====================

    void createAccount() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "        CREATE NEW ACCOUNT              " << endl;
        cout << "========================================" << endl;

        string custID;
        cout << "\nEnter Customer ID: ";
        cin >> custID;

        int custIndex = findCustomerIndex(custID);
        if (custIndex == -1) {
            cout << "\n? Customer not found! Please create customer first." << endl;
            pauseScreen();
            return;
        }

        cout << "\nCustomer: " << customers[custIndex].getFullName() << endl;
        cout << "\nSelect Account Type:" << endl;
        cout << "1. Savings Account (Min: $500, Interest: 3.5%)" << endl;
        cout << "2. Current Account (Min: $1000, Overdraft: $5000)" << endl;
        cout << "3. Fixed Deposit (Min: $10000, Interest: 7.5%)" << endl;
        cout << "0. Cancel" << endl;
        cout << "\nChoice: ";

        int choice;
        cin >> choice;

        string accType;
        double minBalance;
        switch (choice) {
            case 1: accType = "SAVINGS"; minBalance = 500; break;
            case 2: accType = "CURRENT"; minBalance = 1000; break;
            case 3: accType = "FIXED_DEPOSIT"; minBalance = 10000; break;
            case 0: return;
            default:
                cout << "\n? Invalid choice!" << endl;
                pauseScreen();
                return;
        }

        double initialDeposit;
        cout << "\nEnter Initial Deposit Amount: $";
        cin >> initialDeposit;

        if (initialDeposit < minBalance) {
            cout << "\n? Minimum deposit for " << accType << " is $" << minBalance << endl;
            pauseScreen();
            return;
        }

        Account newAccount(custID, accType, initialDeposit);
        accounts.push_back(newAccount);
        customers[custIndex].addAccount(newAccount.getAccountNumber());

        cout << "\n? Account created successfully!" << endl;
        cout << "  Account Number: " << newAccount.getAccountNumber() << endl;
        cout << "  Account Type: " << accType << endl;
        cout << "  Initial Balance: $" << fixed << setprecision(2) << initialDeposit << endl;

        pauseScreen();
    }

    void viewAccount() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         VIEW ACCOUNT DETAILS           " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
        } else {
            accounts[index].displayAccountDetails();
        }

        pauseScreen();
    }

    void viewAccountStatement() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         ACCOUNT STATEMENT              " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
        } else {
            cout << "\n1. Mini Statement (Last 5 transactions)" << endl;
            cout << "2. Full Statement (All transactions)" << endl;
            cout << "Choice: ";
            int stmtChoice;
            cin >> stmtChoice;

            if (stmtChoice == 1) {
                accounts[index].displayMiniStatement();
            } else {
                accounts[index].displayFullStatement();
            }
        }

        pauseScreen();
    }

    void listAllAccounts() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         ALL ACCOUNTS LIST              " << endl;
        cout << "========================================" << endl;

        if (accounts.empty()) {
            cout << "\nNo accounts created yet." << endl;
        } else {
            cout << "\nTotal Accounts: " << accounts.size() << endl;
            cout << "----------------------------------------" << endl;
            for (size_t i = 0; i < accounts.size(); i++) {
                cout << "\n" << (i + 1) << ". " << accounts[i].getAccountNumber() << endl;
                cout << "   Type: " << accounts[i].getAccountType() << endl;
                cout << "   Customer: " << accounts[i].getCustomerID() << endl;
                cout << "   Balance: $" << fixed << setprecision(2) << accounts[i].getBalance() << endl;
                cout << "   Status: " << accounts[i].getStatus() << endl;
            }
        }

        pauseScreen();
    }

    // ==================== BANKING SERVICES ====================

    void deposit() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "            DEPOSIT MONEY               " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
            pauseScreen();
            return;
        }

        if (accounts[index].getStatus() != "ACTIVE") {
            cout << "\n? Account is " << accounts[index].getStatus() << ". Cannot perform transactions." << endl;
            pauseScreen();
            return;
        }

        double amount;
        cout << "Enter Amount to Deposit: $";
        cin >> amount;

        if (accounts[index].deposit(amount)) {
            cout << "\n? Deposit successful!" << endl;
            cout << "  New Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
        }

        pauseScreen();
    }

    void withdraw() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "           WITHDRAW MONEY               " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
            pauseScreen();
            return;
        }

        if (accounts[index].getStatus() != "ACTIVE") {
            cout << "\n? Account is " << accounts[index].getStatus() << ". Cannot perform transactions." << endl;
            pauseScreen();
            return;
        }

        double amount;
        cout << "Enter Amount to Withdraw: $";
        cin >> amount;

        if (accounts[index].withdraw(amount)) {
            cout << "\n? Withdrawal successful!" << endl;
            cout << "  New Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
        }

        pauseScreen();
    }

    void transfer() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         TRANSFER FUNDS                 " << endl;
        cout << "========================================" << endl;

        string fromAcc, toAcc;
        cout << "\nEnter Source Account Number: ";
        cin >> fromAcc;

        int fromIndex = findAccountIndex(fromAcc);
        if (fromIndex == -1) {
            cout << "\n? Source account not found!" << endl;
            pauseScreen();
            return;
        }

        if (accounts[fromIndex].getStatus() != "ACTIVE") {
            cout << "\n? Source account is " << accounts[fromIndex].getStatus() << ". Cannot perform transactions." << endl;
            pauseScreen();
            return;
        }

        cout << "Enter Destination Account Number: ";
        cin >> toAcc;

        int toIndex = findAccountIndex(toAcc);
        if (toIndex == -1) {
            cout << "\n? Destination account not found!" << endl;
            pauseScreen();
            return;
        }

        if (accounts[toIndex].getStatus() != "ACTIVE") {
            cout << "\n? Destination account is " << accounts[toIndex].getStatus() << ". Cannot receive funds." << endl;
            pauseScreen();
            return;
        }

        if (fromAcc == toAcc) {
            cout << "\n? Cannot transfer to the same account!" << endl;
            pauseScreen();
            return;
        }

        double amount;
        cout << "Enter Amount to Transfer: $";
        cin >> amount;

        cout << "\nTransfer Details:" << endl;
        cout << "  From: " << fromAcc << endl;
        cout << "  To: " << toAcc << endl;
        cout << "  Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "\nConfirm transfer? (y/n): ";

        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            if (accounts[fromIndex].transferTo(accounts[toIndex], amount)) {
                cout << "\n? Transfer successful!" << endl;
                cout << "  Source Balance: $" << fixed << setprecision(2) << accounts[fromIndex].getBalance() << endl;
                cout << "  Destination Balance: $" << accounts[toIndex].getBalance() << endl;
            }
        } else {
            cout << "\n? Transfer cancelled." << endl;
        }

        pauseScreen();
    }

    void balanceInquiry() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         BALANCE INQUIRY                " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
        } else {
            cout << "\n+-----------------------------------------+" << endl;
            cout << "¦  BALANCE INFORMATION                    ¦" << endl;
            cout << "+-----------------------------------------¦" << endl;
            cout << "¦ Account Number: " << left << setw(27) << accNum << "¦" << endl;
            cout << "¦ Account Type:  " << setw(28) << accounts[index].getAccountType() << "¦" << endl;
            cout << "¦ Status:        " << setw(28) << accounts[index].getStatus() << "¦" << endl;
            cout << "+-----------------------------------------¦" << endl;
            cout << "¦ Available Balance: $" << right << setw(23) << fixed << setprecision(2) 
                 << accounts[index].getBalance() << " ¦" << endl;
            cout << "¦ Overdraft Limit:   $" << setw(23) << accounts[index].getOverdraftLimit() << " ¦" << endl;
            cout << "¦ Total Available:   $" << setw(23) 
                 << (accounts[index].getBalance() + accounts[index].getOverdraftLimit()) << " ¦" << endl;
            cout << "+-----------------------------------------+" << endl;
        }

        pauseScreen();
    }

    // ==================== ADMIN SERVICES ====================

    void freezeAccount() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         FREEZE ACCOUNT                 " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number to Freeze: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
        } else {
            accounts[index].setStatus("FROZEN");
            cout << "\n? Account " << accNum << " has been frozen." << endl;
        }

        pauseScreen();
    }

    void unfreezeAccount() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "        UNFREEZE ACCOUNT                " << endl;
        cout << "========================================" << endl;

        string accNum;
        cout << "\nEnter Account Number to Unfreeze: ";
        cin >> accNum;

        int index = findAccountIndex(accNum);
        if (index == -1) {
            cout << "\n? Account not found!" << endl;
        } else {
            accounts[index].setStatus("ACTIVE");
            cout << "\n? Account " << accNum << " has been activated." << endl;
        }

        pauseScreen();
    }

    void applyInterestToAll() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "      APPLY INTEREST TO ALL             " << endl;
        cout << "========================================" << endl;

        int count = 0;
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i].getStatus() == "ACTIVE" && accounts[i].getInterestRate() > 0) {
                accounts[i].applyInterest();
                count++;
            }
        }

        cout << "\n? Interest applied to " << count << " account(s)." << endl;
        pauseScreen();
    }

    void bankSummary() {
        clearScreen();
        cout << "========================================" << endl;
        cout << "         BANK SUMMARY REPORT            " << endl;
        cout << "========================================" << endl;

        double totalDeposits = 0;
        int activeAccounts = 0, frozenAccounts = 0;

        for (size_t i = 0; i < accounts.size(); i++) {
            totalDeposits += accounts[i].getBalance();
            if (accounts[i].getStatus() == "ACTIVE") activeAccounts++;
            else if (accounts[i].getStatus() == "FROZEN") frozenAccounts++;
        }

        cout << "\n+-----------------------------------------+" << endl;
        cout << "¦  " << left << setw(38) << bankName << "¦" << endl;
        cout << "¦  " << setw(38) << bankAddress << "¦" << endl;
        cout << "+-----------------------------------------¦" << endl;
        cout << "¦ Total Customers:     " << right << setw(19) << customers.size() << " ¦" << endl;
        cout << "¦ Total Accounts:      " << setw(19) << accounts.size() << " ¦" << endl;
        cout << "¦ Active Accounts:     " << setw(19) << activeAccounts << " ¦" << endl;
        cout << "¦ Frozen Accounts:     " << setw(19) << frozenAccounts << " ¦" << endl;
        cout << "¦ Total Deposits:     $" << setw(18) << fixed << setprecision(2) << totalDeposits << " ¦" << endl;
        cout << "+-----------------------------------------+" << endl;

        pauseScreen();
    }

    // ==================== MENUS ====================

    void customerMenu() {
        int choice;
        do {
            clearScreen();
            cout << "========================================" << endl;
            cout << "      CUSTOMER MANAGEMENT MENU          " << endl;
            cout << "========================================" << endl;
            cout << "1. Create New Customer" << endl;
            cout << "2. View Customer Details" << endl;
            cout << "3. Update Customer Information" << endl;
            cout << "4. List All Customers" << endl;
            cout << "0. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: createCustomer(); break;
                case 2: viewCustomer(); break;
                case 3: updateCustomer(); break;
                case 4: listAllCustomers(); break;
                case 0: break;
                default:
                    cout << "\n? Invalid choice!" << endl;
                    pauseScreen();
            }
        } while (choice != 0);
    }

    void accountMenu() {
        int choice;
        do {
            clearScreen();
            cout << "========================================" << endl;
            cout << "       ACCOUNT MANAGEMENT MENU          " << endl;
            cout << "========================================" << endl;
            cout << "1. Create New Account" << endl;
            cout << "2. View Account Details" << endl;
            cout << "3. View Account Statement" << endl;
            cout << "4. List All Accounts" << endl;
            cout << "0. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: createAccount(); break;
                case 2: viewAccount(); break;
                case 3: viewAccountStatement(); break;
                case 4: listAllAccounts(); break;
                case 0: break;
                default:
                    cout << "\n? Invalid choice!" << endl;
                    pauseScreen();
            }
        } while (choice != 0);
    }

    void servicesMenu() {
        int choice;
        do {
            clearScreen();
            cout << "========================================" << endl;
            cout << "       BANKING SERVICES MENU            " << endl;
            cout << "========================================" << endl;
            cout << "1. Deposit Money" << endl;
            cout << "2. Withdraw Money" << endl;
            cout << "3. Transfer Funds" << endl;
            cout << "4. Balance Inquiry" << endl;
            cout << "0. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: deposit(); break;
                case 2: withdraw(); break;
                case 3: transfer(); break;
                case 4: balanceInquiry(); break;
                case 0: break;
                default:
                    cout << "\n? Invalid choice!" << endl;
                    pauseScreen();
            }
        } while (choice != 0);
    }

    void adminMenu() {
        int choice;
        do {
            clearScreen();
            cout << "========================================" << endl;
            cout << "         ADMIN SERVICES MENU            " << endl;
            cout << "========================================" << endl;
            cout << "1. Freeze Account" << endl;
            cout << "2. Unfreeze Account" << endl;
            cout << "3. Apply Interest to All Accounts" << endl;
            cout << "4. Bank Summary Report" << endl;
            cout << "0. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: freezeAccount(); break;
                case 2: unfreezeAccount(); break;
                case 3: applyInterestToAll(); break;
                case 4: bankSummary(); break;
                case 0: break;
                default:
                    cout << "\n? Invalid choice!" << endl;
                    pauseScreen();
            }
        } while (choice != 0);
    }

    void mainMenu() {
        int choice;
        do {
            clearScreen();
            cout << "+--------------------------------------+" << endl;
            cout << "¦                                      ¦" << endl;
            cout << "¦     " << left << setw(31) << bankName << "¦" << endl;
            cout << "¦     BANKING SYSTEM                   ¦" << endl;
            cout << "¦                                      ¦" << endl;
            cout << "¦--------------------------------------¦" << endl;
            cout << "¦  1. Customer Management              ¦" << endl;
            cout << "¦  2. Account Management               ¦" << endl;
            cout << "¦  3. Banking Services                 ¦" << endl;
            cout << "¦  4. Admin Services                   ¦" << endl;
            cout << "¦                                      ¦" << endl;
            cout << "¦  0. Exit System                      ¦" << endl;
            cout << "¦                                      ¦" << endl;
            cout << "+--------------------------------------+" << endl;
            cout << "\nChoice: ";
            cin >> choice;

            switch (choice) {
                case 1: customerMenu(); break;
                case 2: accountMenu(); break;
                case 3: servicesMenu(); break;
                case 4: adminMenu(); break;
                case 0:
                    clearScreen();
                    cout << "\nThank you for using " << bankName << " Banking System!" << endl;
                    cout << "Goodbye!" << endl;
                    break;
                default:
                    cout << "\n? Invalid choice!" << endl;
                    pauseScreen();
            }
        } while (choice != 0);
    }
};

// ============================================
// MAIN FUNCTION
// ============================================
int main() {
    Bank myBank("NATIONAL TRUST", "123 Finance Street, City Center");

    // Pre-populate with sample data for demonstration
    cout << "Initializing Banking System..." << endl;
    cout << "Loading sample data..." << endl;

    // Note: In a real implementation, you would load from files here
    // For this demo, we start with empty data

    myBank.mainMenu();

    return 0;
}
