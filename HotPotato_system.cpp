#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Constants defining the number of items in each category
const int numSizes = 3;
const int numToppings = 8;
const int numExtras = 5;
const int maxRecent = 20;

// Struct for potato sizes
struct PotatoSize {
    string name;
    double price;
};

// Struct for toppings
struct Topping {
    string name;
    double price;
};

// Struct for extras
struct Extra {
    string name;
    double price;
};

// Functions
void showMenu(double currentCredits);
double addCredits(double currentCredits);
void createOrder(double currentCredits, string recentOrders[]);
void completePurchase(double& currentCredits, double totalCost, string orderSummary, string recentOrders[]);
void displayRecentOrders(const string recentOrders[]);

int main() {
    double currentCredits = 0.0; // Initialize user's credit balance
    string recentOrders[maxRecent] = {};
    int recentOrderCount = 0;
   
    while (true) {
        showMenu(currentCredits);
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                currentCredits = addCredits(currentCredits);
                break;
            case 2:
                createOrder(currentCredits, recentOrders); 
                break;
            case 3:
                displayRecentOrders(recentOrders);
                break;
            case 0:
                cout << "Thank you for visiting Hot Potato! Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

// Function to display the menu.
void showMenu(double currentCredits) {
    cout << "============================" << endl;
    cout << " HOT POTATO " << endl;
    cout << "============================" << endl;
    cout << "1. Add Credits      (Current balance: " << fixed << setprecision(2) << currentCredits <<" credits)" << endl;
    cout << "2. Place an Order" << endl;
    cout << "3. View Recent Orders" << endl;
    cout << "0. Exit" << endl;
    cout << "============================" << endl;
    cout << " Enter your choice: ";
}

double addCredits(double currentCredits) {
    double creditsToAdd;
    cout << "Enter credits to add: ";
    cin >> creditsToAdd;

    if (creditsToAdd > 0) {
        currentCredits += creditsToAdd;
        cout << "Credits added! new balance: " << fixed << setprecision(2) << currentCredits << " credits." << endl;
    } else {
        cout << "Please enter a positive value." << endl;
    }
    return currentCredits;
}

// Function to display recent orders.
void displayRecentOrders(const string recentOrders[]) {
    if (recentOrders[0] == "") {
        cout << "No recent orders to display." << endl;
    } else {
        cout << "Recent Orders:" << endl;
        for (int i = 0; i < maxRecent && recentOrders[i] != ""; i++) {
            cout << i + 1 << ". " << recentOrders[i]  << endl;
        }
    }
}

// Function to make an order.
void createOrder(double currentCredits, string recentOrders[]) {
    // Defines potato sizes and their prices
    PotatoSize sizes[numSizes] = {
        {"Small", 5.00},
        {"Medium", 8.50},
        {"Large", 10.25}
    };

    // Defines topping names and their prices
    Topping toppings[numToppings] = {
        {"Cheese", 1.00},
        {"Butter", 0.40},
        {"Garlic Butter", 0.50},
        {"Beans", 0.75},
        {"Curry Sauce", 1.20},
        {"Mushrooms", 0.80},
        {"Onions", 0.40},
        {"Extra Cheese", 1.50}
    };

    // Defines extras and their prices
    Extra extras[numExtras] = {
        {"Salad Box", 1.50},
        {"Hot Dog", 4.00},
        {"Can of Fizzy Drink", 1.20},
        {"Bottle of Water", 0.80},
        {"Tea", 1.00}
    };
   
    double totalCost = 0.0;
    int choice;
   
    // Select potato size
    cout << "Choose a Potato Size: " << endl;
    for (int i = 0; i < numSizes; i++) {
        cout << i + 1 << ". " << sizes[i].name << " (" << fixed << setprecision(2) << sizes[i].price << " credits)" << endl;
    }
    cin >> choice;

    if (choice >= 1 && choice <= numSizes) {
        totalCost += sizes[choice - 1].price;
        cout << "You chose " << sizes[choice - 1].name << "." << endl;
    } else {
        cout << "Invalid choice. Returning to menu." << endl;
        return;
    }

    // Select topping
    cout << "Choose a Topping: " << endl;
    for (int i = 0; i < numToppings; i++) {
        cout << i + 1 << ". " << toppings[i].name << " (" << fixed << setprecision(2) << toppings[i].price << " credits)" << endl;
    }
    cin >> choice;

    if (choice >= 1 && choice <= numToppings) {
        totalCost += toppings[choice - 1].price;
        cout << "You added " << toppings[choice - 1].name << "." << endl;
    } else {
        cout << "Invalid choice. Returning to menu." << endl;
        return;
    }
   
    // To select another topping if the user wants
    char addMoreTopping;
    cout << "Would you like to add another topping?  (Y/N)" << endl;
    cin >> addMoreTopping;
   
    if (addMoreTopping == 'Y' || addMoreTopping == 'y') {
        cout << "Select another topping: " << endl;
        for (int i = 0; i < numToppings; ++i) {
            cout << i + 1 << ". " << toppings[i].name << " (" << fixed << setprecision(2) << toppings[i].price << " credits)" << endl;
        }
       
        cin >> choice;

        if (choice >= 1 && choice <= numToppings) {
            totalCost += toppings[choice - 1].price;
            cout << "You added " << toppings[choice - 1].name << "." << endl;
        } else {
            cout << "Invalid choice. Using only the first selected." << endl;
        }
    }

    // Select extra
    cout << "Would you like to add an extra? (Enter 0 for no extras)" << endl;
    for (int i = 0; i < numExtras; i++) {
        cout << i + 1 << ". " << extras[i].name << " (" << fixed << setprecision(2) << extras[i].price << " credits)" << endl;
    }
    cin >> choice;

    if (choice >= 1 && choice <= numExtras) {
        totalCost += extras[choice - 1].price;
        cout << "You added " << extras[choice - 1].name << "." << endl;
    } else if (choice != 0) {
        cout << "Invalid choice. No extras added." << endl;
    }

    string orderSummary = "Potato: " + sizes[choice - 1].name + ", Topping: " + toppings[choice - 1].name;
    if (choice >= 1 && choice <= numExtras) {
        orderSummary += ", Extra: " + extras[choice - 1].name;
    }

    completePurchase(currentCredits, totalCost, orderSummary, recentOrders);
    
}

// Displays the user credit balance.
   void completePurchase(double& currentCredits, double totalCost, string orderSummary, string recentOrders[]) {
    if (currentCredits >= totalCost) {
        currentCredits -= totalCost;
        cout << "Purchase successful! Your remaining balance: " << fixed << setprecision(2) << currentCredits << " credits." << endl;

        // Manage recent orders
        if (recentOrders[maxRecent - 1] != "") {
            for (int i = 0; i < maxRecent - 1; i++) {
                recentOrders[i] = recentOrders[i + 1];
            }
        }
        recentOrders[maxRecent - 1] = orderSummary;
    } else {
        cout << "Insufficient credits. You need " << totalCost - currentCredits << " more credits to complete this purchase." << endl;
    }
    
}
