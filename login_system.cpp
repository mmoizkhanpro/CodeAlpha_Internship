#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// simple function to check if username already exists in file
bool usernameExists(string username)
{
    ifstream file("users.txt");
    string savedUsername, savedPassword;

    while (file >> savedUsername >> savedPassword)
    {
        if (savedUsername == username)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// registration function
void registerUser()
{
    string username, password;

    cout << "\n--- Register ---" << endl;
    cout << "Enter username: ";
    cin >> username;

    // check if username already taken
    if (usernameExists(username))
    {
        cout << "Sorry, that username is already taken. Try another one." << endl;
        return;
    }

    cout << "Enter password: ";
    cin >> password;

    // simple validation
    if (username.length() < 3)
    {
        cout << "Username must be at least 3 characters long." << endl;
        return;
    }

    if (password.length() < 4)
    {
        cout << "Password must be at least 4 characters long." << endl;
        return;
    }

    // save to file
    ofstream file("users.txt", ios::app);

    if (!file)
    {
        cout << "Error: Could not open file." << endl;
        return;
    }

    file << username << " " << password << endl;
    file.close();

    cout << "Registration successful! You can now login." << endl;
}

// login function
void loginUser()
{
    string username, password;

    cout << "\n--- Login ---" << endl;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");

    if (!file)
    {
        cout << "No users registered yet." << endl;
        return;
    }

    string savedUsername, savedPassword;
    bool found = false;

    while (file >> savedUsername >> savedPassword)
    {
        if (savedUsername == username && savedPassword == password)
        {
            found = true;
            break;
        }
    }

    file.close();

    if (found)
    {
        cout << "Login successful! Welcome, " << username << "!" << endl;
    }
    else
    {
        cout << "Incorrect username or password. Please try again." << endl;
    }
}

// display all registered users (just usernames, not passwords)
void showUsers()
{
    ifstream file("users.txt");

    if (!file)
    {
        cout << "No users registered yet." << endl;
        return;
    }

    string savedUsername, savedPassword;
    int count = 1;

    cout << "\n--- Registered Users ---" << endl;

    while (file >> savedUsername >> savedPassword)
    {
        cout << count << ". " << savedUsername << endl;
        count++;
    }

    if (count == 1)
    {
        cout << "No users found." << endl;
    }

    file.close();
}

int main()
{
    int choice;

    cout << "==============================" << endl;
    cout << "  Login & Registration System " << endl;
    cout << "==============================" << endl;

    while (true)
    {
        cout << "\n1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Show Registered Users" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            registerUser();
        }
        else if (choice == 2)
        {
            loginUser();
        }
        else if (choice == 3)
        {
            showUsers();
        }
        else if (choice == 4)
        {
            cout << "Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid choice. Enter 1, 2, 3 or 4." << endl;
        }
    }

    return 0;
}
