#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function declarations
void registerUser();
void loginUser();
bool isUsernameTaken(const string& username);

int main() {
    int choice;

    while (true) {
        cout << "\n===============================\n";
        cout << "  LOGIN & REGISTRATION SYSTEM  \n";
        cout << "===============================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice (1-3): ";
        cin >> choice;

        // Clear input buffer to handle strings correctly later
        cin.ignore(); 

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "\nThank you for using the system. Goodbye!\n";
                return 0;
            default:
                cout << "\n[Error] Invalid choice! Please select 1, 2, or 3.\n";
        }
    }
    return 0;
}

// Function to check if a username already exists in the file
bool isUsernameTaken(const string& username) {
    ifstream file("users.txt");
    if (!file.is_open()) {
        return false; // File doesn't exist yet, so username can't be taken
    }

    string existingUser, existingPass;
    while (file >> existingUser >> existingPass) {
        if (existingUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// TASK 2: Registration Function
void registerUser() {
    string username, password;

    cout << "\n--- USER REGISTRATION ---\n";
    cout << "Enter a new username (no spaces): ";
    cin >> username;

    // Check for duplicate username
    if (isUsernameTaken(username)) {
        cout << "\n[Error] Username already exists! Please try a different one.\n";
        return;
    }

    cout << "Enter a new password (no spaces): ";
    cin >> password;

    // Store credentials in the file
    ofstream file("users.txt", ios::app); // Open in append mode
    if (file.is_open()) {
        file << username << " " << password << "\n";
        file.close();
        cout << "\n[Success] Registration completed successfully!\n";
    } else {
        cout << "\n[Error] Could not open database file for saving.\n";
    }
}

// TASK 2: Login Function
void loginUser() {
    string username, password;
    string existingUser, existingPass;
    bool isAuthenticated = false;

    cout << "\n--- USER LOGIN ---\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "\n[Error] No registered users found. Please register first.\n";
        return;
    }

    // Verify identity by reading through the database file
    while (file >> existingUser >> existingPass) {
        if (existingUser == username && existingPass == password) {
            isAuthenticated = true;
            break;
        }
    }
    file.close();

    // Display appropriate success or error messages
    if (isAuthenticated) {
        cout << "\n[Success] Login successful! Welcome back, " << username << ".\n";
    } else {
        cout << "\n[Error] Invalid username or password. Please try again.\n";
    }
}