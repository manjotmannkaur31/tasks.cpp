
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Transaction Class
class Transaction
{
public:
    string type;
    double amount;
    string details;

    Transaction(string t, double a, string d)
    {
        type = t;
        amount = a;
        details = d;
    }

    void display()
    {
        cout << type << " | Rs. " << amount
             << " | " << details << endl;
    }
};

// Account Class
class Account
{
public:
    int accountNumber;
    double balance;
    vector<Transaction> history;

    Account(int accNo, double initialBalance)
    {
        accountNumber = accNo;
        balance = initialBalance;
    }

    // Deposit Function
    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit amount!" << endl;
            return;
        }

        balance += amount;

        history.push_back(
            Transaction("Deposit", amount, "Money deposited"));

        cout << "Amount deposited successfully!" << endl;
    }

    // Withdrawal Function
    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid withdrawal amount!" << endl;
        }
        else if (amount > balance)
        {
            cout << "Insufficient balance!" << endl;
        }
        else
        {
            balance -= amount;

            history.push_back(
                Transaction("Withdrawal", amount, "Money withdrawn"));

            cout << "Withdrawal successful!" << endl;
        }
    }

    // Fund Transfer Function
    void transfer(Account &receiver, double amount)
    {
        if (&receiver == this)
        {
            cout << "Cannot transfer to the same account!" << endl;
            return;
        }

        if (amount <= 0)
        {
            cout << "Invalid transfer amount!" << endl;
        }
        else if (amount > balance)
        {
            cout << "Insufficient balance!" << endl;
        }
        else
        {
            balance -= amount;
            receiver.balance += amount;

            history.push_back(
                Transaction("Transfer", amount,
                            "Money transferred"));

            receiver.history.push_back(
                Transaction("Received", amount,
                            "Money received"));

            cout << "Fund transferred successfully!" << endl;
        }
    }

    // Display Account Information
    void displayAccount()
    {
        cout << "\nAccount Number: " << accountNumber << endl;
        cout << "Available Balance: Rs. "
             << fixed << setprecision(2) << balance << endl;
    }

    // Display Transaction History
    void displayHistory()
    {
        cout << "\n===== TRANSACTION HISTORY =====" << endl;

        if (history.empty())
        {
            cout << "No transactions available." << endl;
            return;
        }

        int start = history.size() > 5
                    ? history.size() - 5 : 0;

        for (int i = history.size() - 1; i >= start; i--)
        {
            history[i].display();
        }
    }
};

// Customer Class
class Customer
{
public:
    string name;
    string phone;
    Account *account;

    Customer(string n, string p, Account *a)
    {
        name = n;
        phone = p;
        account = a;
    }

    void displayCustomer()
    {
        cout << "\nCustomer Name: " << name << endl;
        cout << "Phone Number: " << phone << endl;
        account->displayAccount();
    }
};

// Main Function
int main()
{
    Account *accounts[100];
    Customer *customers[100];

    int count = 0;
    int choice;
    int accNo = 1001;

    do
    {
        cout << "\n===== BANKING SYSTEM =====" << endl;
        cout << "1. Create Customer Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Transfer Money" << endl;
        cout << "5. Display Account Information" << endl;
        cout << "6. View Recent Transactions" << endl;
        cout << "7. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        int num;
        double amount;

        switch (choice)
        {
            case 1:
            {
                if (count >= 100)
                {
                    cout << "Bank account limit reached!" << endl;
                    break;
                }

                string name, phone;

                cout << "Enter Customer Name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter Phone Number: ";
                cin >> phone;

                accounts[count] = new Account(accNo, 0);

                customers[count] =
                    new Customer(name, phone, accounts[count]);

                cout << "Account Created Successfully!" << endl;
                cout << "Account Number: " << accNo << endl;

                accNo++;
                count++;
                break;
            }

            case 2:
            {
                cout << "Enter Account Number: ";
                cin >> num;

                bool found = false;

                for (int i = 0; i < count; i++)
                {
                    if (accounts[i]->accountNumber == num)
                    {
                        cout << "Enter Amount: ";
                        cin >> amount;

                        accounts[i]->deposit(amount);
                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "Account not found!" << endl;

                break;
            }

            case 3:
            {
                cout << "Enter Account Number: ";
                cin >> num;

                bool found = false;

                for (int i = 0; i < count; i++)
                {
                    if (accounts[i]->accountNumber == num)
                    {
                        cout << "Enter Amount: ";
                        cin >> amount;

                        accounts[i]->withdraw(amount);
                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "Account not found!" << endl;

                break;
            }

            case 4:
            {
                int sender, receiver;

                cout << "Enter Sender Account Number: ";
                cin >> sender;

                cout << "Enter Receiver Account Number: ";
                cin >> receiver;

                Account *a1 = nullptr;
                Account *a2 = nullptr;

                for (int i = 0; i < count; i++)
                {
                    if (accounts[i]->accountNumber == sender)
                        a1 = accounts[i];

                    if (accounts[i]->accountNumber == receiver)
                        a2 = accounts[i];
                }

                if (a1 != nullptr && a2 != nullptr)
                {
                    cout << "Enter Transfer Amount: ";
                    cin >> amount;

                    a1->transfer(*a2, amount);
                }
                else
                {
                    cout << "Invalid account number!" << endl;
                }

                break;
            }

            case 5:
            {
                cout << "Enter Account Number: ";
                cin >> num;

                bool found = false;

                for (int i = 0; i < count; i++)
                {
                    if (accounts[i]->accountNumber == num)
                    {
                        customers[i]->displayCustomer();
                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "Account not found!" << endl;

                break;
            }

            case 6:
            {
                cout << "Enter Account Number: ";
                cin >> num;

                bool found = false;

                for (int i = 0; i < count; i++)
                {
                    if (accounts[i]->accountNumber == num)
                    {
                        accounts[i]->displayHistory();
                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "Account not found!" << endl;

                break;
            }

            case 7:
                cout << "Thank you for using our Banking System!" << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 7);

    // Free allocated memory
    for (int i = 0; i < count; i++)
    {
        delete customers[i];
        delete accounts[i];
    }

    return 0;
}


