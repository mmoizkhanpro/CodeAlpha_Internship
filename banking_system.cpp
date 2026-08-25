#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// structure to store one transaction
struct Transaction
{
    string type;
    float amount;
};

// structure to store one account
struct Account
{
    string accountNumber;
    string customerName;
    float balance;
    vector<Transaction> transactions;
};

// all accounts stored in a vector
vector<Account> accounts;

// generate a simple account number
string generateAccountNumber()
{
    int num = 1000 + accounts.size() + 1;
    return "ACC" + to_string(num);
}

// find account by account number, returns index or -1
int findAccount(string accNum)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountNumber == accNum)
            return i;
    }
    return -1;
}

// create a new account
void createAccount()
{
    Account acc;
    float initialDeposit;

    cout << "\n--- Create New Account ---" << endl;
    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, acc.customerName);

    cout << "Enter initial deposit: ";
    cin >> initialDeposit;

    if (initialDeposit < 0)
    {
        cout << "Invalid amount." << endl;
        return;
    }

    acc.accountNumber = generateAccountNumber();
    acc.balance = initialDeposit;

    Transaction t;
    t.type = "Initial Deposit";
    t.amount = initialDeposit;
    acc.transactions.push_back(t);

    accounts.push_back(acc);

    cout << "Account created successfully!" << endl;
    cout << "Your Account Number: " << acc.accountNumber << endl;

    // save to file
    ofstream file("accounts.txt", ios::app);
    if (file)
    {
        file << acc.accountNumber << " " << acc.customerName << " " << acc.balance << endl;
        file.close();
    }
}

// deposit money
void deposit()
{
    string accNum;
    float amount;

    cout << "\n--- Deposit ---" << endl;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccount(accNum);

    if (index == -1)
    {
        cout << "Account not found." << endl;
        return;
    }

    cout << "Enter amount to deposit: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount." << endl;
        return;
    }

    accounts[index].balance += amount;

    Transaction t;
    t.type = "Deposit";
    t.amount = amount;
    accounts[index].transactions.push_back(t);

    cout << "Deposit successful!" << endl;
    cout << "New Balance: " << accounts[index].balance << endl;
}

// withdraw money
void withdraw()
{
    string accNum;
    float amount;

    cout << "\n--- Withdrawal ---" << endl;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccount(accNum);

    if (index == -1)
    {
        cout << "Account not found." << endl;
        return;
    }

    cout << "Enter amount to withdraw: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount." << endl;
        return;
    }

    if (amount > accounts[index].balance)
    {
        cout << "Insufficient balance." << endl;
        return;
    }

    accounts[index].balance -= amount;

    Transaction t;
    t.type = "Withdrawal";
    t.amount = amount;
    accounts[index].transactions.push_back(t);

    cout << "Withdrawal successful!" << endl;
    cout << "New Balance: " << accounts[index].balance << endl;
}

// transfer money between two accounts
void transfer()
{
    string fromAcc, toAcc;
    float amount;

    cout << "\n--- Fund Transfer ---" << endl;
    cout << "Enter your account number: ";
    cin >> fromAcc;

    int fromIndex = findAccount(fromAcc);

    if (fromIndex == -1)
    {
        cout << "Your account not found." << endl;
        return;
    }

    cout << "Enter account number to transfer to: ";
    cin >> toAcc;

    int toIndex = findAccount(toAcc);

    if (toIndex == -1)
    {
        cout << "Recipient account not found." << endl;
        return;
    }

    if (fromAcc == toAcc)
    {
        cout << "Cannot transfer to the same account." << endl;
        return;
    }

    cout << "Enter amount to transfer: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount." << endl;
        return;
    }

    if (amount > accounts[fromIndex].balance)
    {
        cout << "Insufficient balance." << endl;
        return;
    }

    accounts[fromIndex].balance -= amount;
    accounts[toIndex].balance += amount;

    Transaction t1;
    t1.type = "Transfer Out to " + toAcc;
    t1.amount = amount;
    accounts[fromIndex].transactions.push_back(t1);

    Transaction t2;
    t2.type = "Transfer In from " + fromAcc;
    t2.amount = amount;
    accounts[toIndex].transactions.push_back(t2);

    cout << "Transfer successful!" << endl;
    cout << "Your new balance: " << accounts[fromIndex].balance << endl;
}

// view account details and transaction history
void viewAccount()
{
    string accNum;

    cout << "\n--- Account Details ---" << endl;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccount(accNum);

    if (index == -1)
    {
        cout << "Account not found." << endl;
        return;
    }

    cout << "\n==============================" << endl;
    cout << "Account Number : " << accounts[index].accountNumber << endl;
    cout << "Customer Name  : " << accounts[index].customerName << endl;
    cout << "Balance        : " << accounts[index].balance << endl;
    cout << "==============================" << endl;

    cout << "\nTransaction History:" << endl;
    cout << "------------------------------" << endl;

    if (accounts[index].transactions.empty())
    {
        cout << "No transactions yet." << endl;
    }
    else
    {
        for (int i = 0; i < accounts[index].transactions.size(); i++)
        {
            cout << i + 1 << ". " << accounts[index].transactions[i].type
                 << "  ->  " << accounts[index].transactions[i].amount << endl;
        }
    }

    cout << "------------------------------" << endl;
}

// save all accounts to file
void saveAllAccounts()
{
    ofstream file("accounts.txt");

    if (!file)
    {
        cout << "Could not save to file." << endl;
        return;
    }

    for (int i = 0; i < accounts.size(); i++)
    {
        file << accounts[i].accountNumber << " "
             << accounts[i].customerName << " "
             << accounts[i].balance << endl;
    }

    file.close();
    cout << "All accounts saved to accounts.txt" << endl;
}

// load accounts from file at startup
void loadAccounts()
{
    ifstream file("accounts.txt");

    if (!file)
        return;

    Account acc;
    while (file >> acc.accountNumber >> acc.customerName >> acc.balance)
    {
        accounts.push_back(acc);
    }

    file.close();
}

int main()
{
    loadAccounts();

    int choice;

    cout << "==============================" << endl;
    cout << "       Banking System         " << endl;
    cout << "==============================" << endl;

    while (true)
    {
        cout << "\n1. Create Account" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Transfer Funds" << endl;
        cout << "5. View Account & Transactions" << endl;
        cout << "6. Save & Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            createAccount();
        }
        else if (choice == 2)
        {
            deposit();
        }
        else if (choice == 3)
        {
            withdraw();
        }
        else if (choice == 4)
        {
            transfer();
        }
        else if (choice == 5)
        {
            viewAccount();
        }
        else if (choice == 6)
        {
            saveAllAccounts();
            cout << "Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}
