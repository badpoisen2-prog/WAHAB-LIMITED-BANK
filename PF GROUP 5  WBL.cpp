//PROJECT : BANKING MANAGEMENT SYSTEM  
//TITLE : WAHAB BANK LIMITED
//THIS PROGRAM SHOWS A C++ banking system designed to simulate basic banking operations.
//GROUP MEMBERS : ROMEZA RAFAQAT , HAMZA KAZMI , MALIK WAHAB , TAUHEED FAISAL 

#include <iostream>  
#include <fstream>   
#include <string>    
using namespace std;

// Global parallel arrays
string names[50];
string pins[50];          // stored as string so leading zeros (like 0123) are not lost
int accountNumbers[50];
double balances[50];

// 2D array: 50 rows (customers) x 100 columns (transactions per customer)
string history[50][100];
int historyCount[50];     // tracks how many transactions each customer has made

int totalAccounts = 0;    // tracks total registered accounts in the bank


// Saves (or updates) one customer's data into their own text file
void saveAccount(int index)
{
    // Build filename like "account_1001.txt" using to_string()
    string fileName = "account_" + to_string(accountNumbers[index]) + ".txt";
    
    ofstream file(fileName);

    file << "========== ACCOUNT DETAILS ==========" << endl;
    file << "Account Number: " << accountNumbers[index] << endl;
    file << "Customer Name: " << names[index] << endl;
    file << "PIN: " << pins[index] << endl;
    file << "Balance: " << balances[index] << endl;

    file << endl;
    file << "========== TRANSACTION HISTORY ==========" << endl;

    file << "History Count: " << historyCount[index] << endl;

    for (int i = 0; i < historyCount[index]; i++)
    {
        file << history[index][i] << endl;
    }

    file.close();
}


// Loads all previously saved accounts from files when the program starts
void loadAccounts()
{
    ifstream listFile("account_list.txt");

    totalAccounts = 0;

    // Read account numbers one by one until file ends or 50 limit is reached
    while (totalAccounts < 50 &&
           listFile >> accountNumbers[totalAccounts])
    {
        string fileName = "account_" + to_string(accountNumbers[totalAccounts]) + ".txt";

        ifstream file(fileName);

        if (file)
        {
            string line;

            // Skip heading and account number lines (already read from account_list.txt)
            getline(file, line);
            getline(file, line);

            // substr() cuts out the label prefix so we only keep the actual value
            getline(file, line);
            names[totalAccounts] = line.substr(15);          // skips "Customer Name: "

            getline(file, line);
            pins[totalAccounts] = line.substr(5);            // skips "PIN: "

            getline(file, line);
            balances[totalAccounts] = stod(line.substr(9));  // skips "Balance: " & converts to double

            // Skip blank line and transaction history heading
            getline(file, line);
            getline(file, line);

            getline(file, line);
            historyCount[totalAccounts] = stoi(line.substr(15)); // skips "History Count: " & converts to int

            // Safety check so we never load more than 100 transactions
            if (historyCount[totalAccounts] > 100)
            {
                historyCount[totalAccounts] = 100;
            }

            for (int i = 0; i < historyCount[totalAccounts]; i++)
            {
                getline(file, history[totalAccounts][i]);
            }

            file.close();
            totalAccounts++;
        }
    }

    listFile.close();
}


// Registers a new customer and saves their account to files
void createAccount()
{
    if (totalAccounts >= 50)
    {
        cout << "Account limit reached!" << endl;
        return;
    }

    // Auto-generate account numbers starting from 1001
    accountNumbers[totalAccounts] = 1001 + totalAccounts;

    cout << "\nEnter customer name: ";
    cin.ignore();  // clears leftover Enter key from cin >> choice so getline works properly
    getline(cin, names[totalAccounts]);  

    cout << "Create a PIN: ";
    cin >> pins[totalAccounts];

    cout << "Enter starting balance: ";
    cin >> balances[totalAccounts];

    if (balances[totalAccounts] < 0)
    {
        cout << "Invalid balance!" << endl;
        return;
    }

    // Record the first entry in transaction history
    historyCount[totalAccounts] = 1;
    history[totalAccounts][0] = "Account Created";

    saveAccount(totalAccounts);

    // ios::app appends the new account number to the end without erasing older ones
    ofstream listFile("account_list.txt", ios::app);
    listFile << accountNumbers[totalAccounts] << endl;
    listFile.close();

    cout << "\nAccount created successfully!" << endl;
    cout << "Your account number is: " << accountNumbers[totalAccounts] << endl;

    totalAccounts++;
}


// Verifies credentials and returns the customer's array index (or -1 if login fails)
int login()
{
    int acc;
    string pin;

    cout << "\nEnter account number: ";
    cin >> acc;

    cout << "Enter PIN: ";
    cin >> pin;

    for (int i = 0; i < totalAccounts; i++)
    {
        // Both account number and PIN must match at the same index
        if (accountNumbers[i] == acc && pins[i] == pin)
        {
            cout << "\nLogin successful!" << endl;
            return i;
        }
    }

    cout << "\nInvalid account number or PIN!" << endl;
    return -1;  // -1 means not found (because 0 is a valid customer index)
}


// Adds a new transaction message to the customer's row in the 2D history array
void addHistory(int index, string message)
{
    if (historyCount[index] < 100)
    {
        history[index][historyCount[index]] = message;
        historyCount[index]++;
    }
    else
    {
        cout << "Transaction history is full!" << endl;
    }
}


// Displays the logged-in customer's current balance
void checkBalance(int index)
{
    cout << "\nCurrent balance: Rs. " << balances[index] << endl;
}


// Deposits money into the logged-in customer's account
void depositMoney(int index)
{
    double amount;

    if (historyCount[index] >= 100)
    {
        cout << "Transaction history is full!" << endl;
        return;
    }

    cout << "Enter amount to deposit: ";
    cin >> amount;

    if (amount > 0)
    {
        balances[index] = balances[index] + amount;

        addHistory(index, "Deposited: Rs. " + to_string(amount));
        saveAccount(index);  // update the file right after changing balance & history

        cout << "Money deposited successfully!" << endl;
    }
    else
    {
        cout << "Invalid amount!" << endl;
    }
}


// Withdraws money from the logged-in customer's account
void withdrawMoney(int index)
{
    double amount;

    if (historyCount[index] >= 100)
    {
        cout << "Transaction history is full!" << endl;
        return;
    }

    cout << "Enter amount to withdraw: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount!" << endl;
    }
    else if (amount > balances[index])
    {
        cout << "Insufficient balance!" << endl;
    }
    else
    {
        balances[index] = balances[index] - amount;

        addHistory(index, "Withdrawn: Rs. " + to_string(amount));
        saveAccount(index);

        cout << "Money withdrawn successfully!" << endl;
    }
}


// Transfers money from logged-in user (index) to another account (receiverIndex)
void transferMoney(int index)
{
    int receiverAccount;
    int receiverIndex = -1;  // starts at -1 until receiver is found
    double amount;

    cout << "\nEnter receiver account number: ";
    cin >> receiverAccount;

    // Search for receiver's array index
    for (int i = 0; i < totalAccounts; i++)
    {
        if (accountNumbers[i] == receiverAccount)
        {
            receiverIndex = i;
            break;  
        }
    }

    if (receiverIndex == -1)
    {
        cout << "Receiver account not found!" << endl;
        return;
    }

    if (receiverIndex == index)
    {
        cout << "You cannot transfer money to your own account!" << endl;
        return;
    }

    // Stop if either sender's or receiver's history is full
    if (historyCount[index] >= 100 ||
        historyCount[receiverIndex] >= 100)
    {
        cout << "Transaction history is full!" << endl;
        return;
    }

    cout << "Enter amount to transfer: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount!" << endl;
    }
    else if (amount > balances[index])
    {
        cout << "Insufficient balance!" << endl;
    }
    else
    {
        // Update balances for both accounts
        balances[index] = balances[index] - amount;
        balances[receiverIndex] = balances[receiverIndex] + amount;

        // Record transaction in both accounts' histories
        addHistory(index, "Transferred: Rs. " + to_string(amount)
                   + " to Account " + to_string(receiverAccount));

        addHistory(receiverIndex, "Received: Rs. " + to_string(amount)
                   + " from Account " + to_string(accountNumbers[index]));

        // Save both updated accounts to their separate files
        saveAccount(index);
        saveAccount(receiverIndex);

        cout << "\nMoney transferred successfully!" << endl;
    }
}


// Prints all saved transactions for the logged-in customer
void showHistory(int index)
{
    cout << "\n========== TRANSACTION HISTORY ==========" << endl;

    if (historyCount[index] == 0)
    {
        cout << "No transactions found." << endl;
    }

    for (int i = 0; i < historyCount[index]; i++)
    {
        cout << i + 1 << ". " << history[index][i] << endl;  // i + 1 prints 1, 2, 3... instead of 0, 1, 2...
    }
}


// Dashboard menu shown after a customer logs in
void accountMenu(int index)
{
    int choice;

    // Keeps showing the menu until the user selects 6 (Logout)
    do
    {
        cout << "\n========== WAHAB BANK LIMITED ==========" << endl;
        cout << "1. Check Balance" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Transaction History" << endl;
        cout << "5. Transfer Money" << endl;
        cout << "6. Logout" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                checkBalance(index);
                break;

            case 2:
                depositMoney(index);
                break;

            case 3:
                withdrawMoney(index);
                break;

            case 4:
                showHistory(index);
                break;

            case 5:
                transferMoney(index);
                break;

            case 6:
                cout << "Logged out successfully!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 6);
}


// Main function: program starts here
int main()
{
    loadAccounts();  // load saved accounts from files before showing the menu

    int choice;

    do
    {
        cout << "\n========== WAHAB BANK LIMITED ==========" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
            {
                int index = login();

                // Open account menu only if login succeeded
                if (index != -1)
                {
                    accountMenu(index);
                }

                break;
            }

            case 3:
                cout << "Thank you for using WAHAB BANK LIMITED!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 3);

    return 0;
}