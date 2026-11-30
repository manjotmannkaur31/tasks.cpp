
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Registration Function
void registration()
{
    string username, password, u, p;

    cout << "\n===== REGISTRATION =====" << endl;

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    // Validate input
    if (username.length() < 3 || password.length() < 6)
    {
        cout << "Username must have at least 3 characters "
             << "and password at least 6 characters." << endl;
        return;
    }

    // Check duplicate username
    ifstream read("users.txt");

    while (read >> u >> p)
    {
        if (u == username)
        {
            cout << "Username already exists!" << endl;
            read.close();
            return;
        }
    }

    read.close();

    // Store credentials
    ofstream file("users.txt", ios::app);

    if (!file)
    {
        cout << "Error opening file!" << endl;
        return;
    }

    file << username << " " << password << endl;
    file.close();

    cout << "Registration Successful!" << endl;
}

// Login Function
void login()
{
    string username, password, u, p;
    bool found = false;

    cout << "\n===== LOGIN =====" << endl;

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    ifstream file("users.txt");

    if (!file)
    {
        cout << "No registered users found!" << endl;
        return;
    }

    while (file >> u >> p)
    {
        if (u == username && p == password)
        {
            found = true;
            break;
        }
    }

    file.close();

    if (found)
        cout << "Login Successful! Welcome " << username << endl;
    else
        cout << "Invalid Username or Password!" << endl;
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n===== LOGIN AND REGISTRATION SYSTEM =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registration();
                break;

            case 2:
                login();
                break;

            case 3:
                cout << "Thank you for using the system!" << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 3);

    return 0;
}
