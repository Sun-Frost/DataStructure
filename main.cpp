/*
Restaurant Order Management System
Course: CSIS216 - Data Structures
Instructor: Dr. Houda Ghamlouch
Team Members: <Farah Amer,Rana Shayya>

Purpose:
- This program is designed to manage a restaurant's order system.
- It allows users to manage menu items, process customer orders, and calculate total revenue.

Key Features:
- Menu Management: Add, delete, and reset menu items.
- Order Processing: Place, process, and display customer orders.
- Revenue Calculation: Calculate and display the total revenue from completed orders.
- Data Persistence: Save menu and completed orders to files for later use.

Functionalities:
1. Display the menu.
2. Add a new menu item.
3. Delete a menu item by ID or name.
4. Reset the menu.
5. Add a new customer order.
6. Process the next customer order.
7. Display pending and completed orders.
8. Delete a pending order by its ID.
9. Calculate the total amount of sold orders.
10. Save completed orders to a file.
11. Exit the program.
*/

#include <fstream>
#include <iostream>
#include <limits>
#include "Stack.h"
#include "Queue.h"

using namespace std;

// Functions prototypes
void displayChoices();

void loadMenuFromFile(List &menu, const string &filename);

void saveMenuToFile(List &menu, const string &filename);

int main() {
    List menu;
    loadMenuFromFile(menu, "menu.txt");
    List orderItems;

    Stack completedOrders;
    Queue pendingOrders;

    int choice;

    cout << "--- Restaurant Order Management System ---" << endl;
    do {
        displayChoices();
        cout << "Enter your choice: ";
        cin >> choice;

        // Validate the user's input, if it is invalid, ignore the max number of characters until the delimiter \n
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            /* Case 1: Display the current menu
            Explanation: Displays the list of menu items. */
            case 1: {
                if (menu.empty()) {
                    cout << "---> Menu is empty" << endl;
                } else {
                    menu.displayMenu(cout);
                }
                break;
            }
            /* Case 2: Add a new menu item to the menu
            Explanation: Allows the user to input details of a new menu item (name, description, price), makes sure that
            the menu item does not exist in the menu, adds it to the menu, and then save the updated menu directly. */

            case 2: {
                MenuItem item;
                cin >> item;
                if (menu.insertMenuItem(item)) {
                    cout << "---> Menu Item added successfully to the menu." << endl;
                }
                saveMenuToFile(menu, "menu.txt");
                break;
            }
            /* Case 3: Delete a menu item by ID or name
            Explanation: The user can delete a menu item either by its ID or by its name and description.
            In option id, it can print the menu if the user wants to delete by ID because he/she might not know the id of the item.
            In option name, assume that the user knows the name of the item (case in-sensitive). */

            case 3: {
                int option;
                cin.ignore();
                if (menu.empty()) {
                    cout << "---> Menu is empty!" << endl;
                } else {
                    cout << "Do you want to delete by ID or by name? (1 for ID, 2 for Name) : ";
                    cin >> option;
                    if (option == 1) {
                        char yesNo;
                        cout << "Do you want to check the menu? (Y/N)" << endl;
                        cin >> yesNo;
                        while (yesNo != 'y' && yesNo != 'Y' && yesNo != 'n' && yesNo != 'N') {
                            cout << "Invalid input.\nPlease enter Y or N:" << endl;
                            cin >> yesNo;
                        }
                        if (yesNo == 'y' || yesNo == 'Y') {
                            cout << menu << endl;
                        }
                        int id;
                        cout << "Enter the ID of the item you want to delete: ";
                        cin >> id;
                        menu.deleteMenuItem(id - 1);
                    } else if (option == 2) {
                        string name;
                        cin.ignore();
                        cout << "Enter the name of the item you want to delete: ";
                        getline(cin, name);
                        string description;
                        cout << "Enter the description of the item you want to delete: ";
                        getline(cin, description);
                        menu.deleteMenuItemByName(name, description);
                    } else {
                        cout << "Invalid Choice" << endl;
                    }
                }
                saveMenuToFile(menu, "menu.txt");
                break;
            }
            /* Case 4: Clear all menu items.
            Explanation: Clears the menu and save the updates to the file. */

            case 4: {
                menu.resetMenu();
                saveMenuToFile(menu, "menu.txt");
                cout << "---> Menu reset successfully!" << endl;
                break;
            }
            /* Case 5: Add a new customer order
            Explanation: Allows the user to input a customer's order by selecting menu items, validates the input,
            makes sure that the ids are valid ids in the menu, then adds the item directly without checking for duplicates allowing the customer to order the same item many times.
            The order is then added to the queue of pending orders. */

            case 5: {
                cin.ignore();
                cout << "Enter customer name: ";
                string customerName;
                getline(cin, customerName);
                cout << "Enter item IDs (0 to finish): ";
                List selectedItems; // List to store selected items for the order
                int id;
                while (true) {
                    cin >> id;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input. Please enter a valid item ID or 0 to finish.\n";
                        continue;
                    }

                    if (id == 0) {
                        break;
                    }

                    if (id < 0 || id >= menu.size()) {
                        cout << "Invalid ID: " << id << ".\n";
                    } else {
                        MenuItem item = menu.getMenuItem(id);
                        selectedItems.insertMenuItemToOrder(menu, item);
                    }
                }

                if (selectedItems.size() == 0) {
                    cout << "---> No valid items selected. Order not created.\n";
                } else {
                    Order newOrder(customerName, selectedItems);
                    pendingOrders.enqueue(newOrder);
                    cout << "Order added successfully!\n";
                }
                break;
            }
            /* Case 6: Process the next customer order
            Explanation: Dequeues the first order from the pending queue and pushes it to the completed stack. */

            case 6: {
                Order temp = pendingOrders.front();
                if (pendingOrders.dequeue()) {
                    cout << "Processing order for " << temp.getCustomer() << "..." << endl;
                    completedOrders.push(temp);
                    cout << "Order processed successfully!\n";
                }
                break;
            }
            /* Case 7: Display pending and completed orders
            Explanation: Displays all the pending and completed orders if existed, otherwise "No orders found". */

            case 7: {
                if (pendingOrders.empty() && completedOrders.empty()) {
                    cout << "No orders found!\n";
                } else if (pendingOrders.empty()) {
                    cout << completedOrders << endl;
                } else if (completedOrders.empty()) {
                    cout << pendingOrders << endl;
                } else {
                    cout << pendingOrders << endl;
                    cout << completedOrders << endl;
                }
                break;
            }
            /* Case 8: Delete a pending order by ID
            Explanation: Allows the user to delete a pending order by specifying its ID.
            There is an options to display the pending orders to know the order ID.
            No option to delete by name because customers can have the same name. */

            case 8: {
                if (pendingOrders.empty()) {
                    cout << "No orders found!\n";
                } else {
                    char yesNo;
                    cout << "Do you want to check the orders? (Y/N)" << endl;
                    cin >> yesNo;
                    while (yesNo != 'y' && yesNo != 'Y' && yesNo != 'n' && yesNo != 'N') {
                        cout << "Invalid input.\nPlease enter Y or N:" << endl;
                        cin >> yesNo;
                    }
                    if (yesNo == 'y' || yesNo == 'Y') {
                        cout << pendingOrders;
                    }
                    cout << "Enter order ID to delete: ";
                    int id;
                    cin >> id;
                    while (true) {
                        cin >> id;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Invalid input.\nEnter a number:";
                        } else {
                            char extra;
                            cin.get(extra);
                            if (extra != '\n') {
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "Invalid input.\nPlease enter a number:";
                            } else {
                                break;
                            }
                        }
                    }

                    Queue tempQueue;
                    bool orderFound = false;
                    int index = 1;

                    while (!pendingOrders.empty()) {
                        Order temp = pendingOrders.front();
                        pendingOrders.dequeue();

                        if (index == id) {
                            orderFound = true;
                        } else {
                            tempQueue.enqueue(temp);
                        }
                        index++;
                    }

                    while (!tempQueue.empty()) {
                        pendingOrders.enqueue(tempQueue.front());
                        tempQueue.dequeue();
                    }

                    if (orderFound) {
                        cout << "Order " << id << " deleted successfully!\n";
                    } else {
                        cout << "Order ID not found!\n";
                    }
                }
                break;
            }
            /* Case 9: Calculate the total amount of sold orders
            Explanation: Displays the total revenue from all processed (completed) orders. */

            case 9: {
                cout << "--Total Revenue--" << endl;
                Stack tempStack = completedOrders;
                for (int i = 1; !tempStack.empty(); i++) {
                    Order temp = tempStack.top();
                    cout << "Order " << i << ": $" << temp.getTotalPrice() << "\n";
                    tempStack.pop();
                }
                cout << "Total Sold: $" << completedOrders.getTotalRevenue() << endl;
                break;
            }

            /* Case 10: Save completed orders to a file, each order with its information.*/
            case 10: {
                cout<< "Saving completed orders to file..."<<endl;
                completedOrders.saveToFile("completedOrders.txt");
                cout << "Orders saved successfully!\n";

                break;
            }

            /* Case 11: Save the menu then exit the program by displaying a message.*/
            case 11: {
                saveMenuToFile(menu, "menu.txt");
                cout << "Exiting the program... Goodbye!" << endl;
                break;
            }

            /* Default case: Handle the invalid choices */
            default: {
                cout << "Invalid Choice." << endl;
                break;
            }
        }
    } while (choice != 11);

    return 0;
}


void displayChoices() {
    cout <<
            "1. Display Menu\n"
            "2. Add Menu Item\n"
            "3. Delete Menu Item\n"
            "4. Reset Menu\n"
            "5. Add New Order\n"
            "6. Process Next Order\n"
            "7. Display Orders\n"
            "8. Delete Order\n"
            "9. Calculate Total Amount of Sold Orders\n"
            "10. Save Completed Orders to File\n"
            "11. Exit" << endl;
}

/*
 *   loadMenuFromFile: This function reads a file containing menu item details and loads them to the menu List .
 *   The file is expected to have a specific format, where each menu item
 *   is described by a set of properties (such as ID, name, description, and price).
 *   It ensures that the menu is loaded correctly from the file, and any errors during
 *   the file reading process are reported to the user. The function is called at the start
 *   of the program to load the menu from a file, which can then be used to display,
 *   update, or process orders.
 *   It uses stod that parses a string to a double value, and substr to get the subString from each line
 */
void loadMenuFromFile(List &menu, const string &fileName) {
    ifstream menuFile(fileName);
    if (!menuFile) {
        cerr << "Error: Unable to open file " << fileName << endl;
        return;
    }

    string row;

    while (getline(menuFile, row)) {
        int comma1 = row.find(',');
        int comma2 = row.find(',', comma1 + 1);
        int comma3 = row.find(',', comma2 + 1);


        if (comma1 != -1 && comma2 != -1 && comma3 != -1) {
            string name = row.substr(comma1 + 1, comma2 - comma1 - 1);
            string description = row.substr(comma2 + 1, comma3 - comma2 - 1);
            double price = stod(row.substr(comma3 + 1));

            MenuItem item(name, description, price);
            menu.insertMenuItem(item);
        } else {
            cerr << "Wrong row in file: " << row << endl;
        }
    }

    menuFile.close();
}

/*   saveMenuToFile: This function takes the current menu and writes it to a
 *   file in a specific format. Each menu item, including its ID, name, description, and price,
 *   is written to the file. This function is useful for saving the state of the menu
 *   after any changes (e.g., adding, deleting, or modifying items), so the updated
 *   menu can be loaded the next time the program is run.*/

void saveMenuToFile(List &menu, const string &fileName) {
    ofstream file(fileName);

    for (int i = 0; i < menu.size(); i++) {
        MenuItem item = menu.getMenuItem(i);
        file << i + 1 << "," << item.getName() << "," << item.getDescription() << "," << item.getPrice() << endl;
    }

    file.close();
}
