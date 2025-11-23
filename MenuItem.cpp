/* MenuItem.cpp class that defines the methods in MenuItem.h */

#include "MenuItem.h"
#include <limits>

MenuItem::MenuItem()
{
    setMenuItem("", "", 0);
}

MenuItem::MenuItem(string name, string description, double price)
{
    setMenuItem(name, description, price);
}

void MenuItem::setMenuItem(string name, string description, double price)
{
    this->name = name;
    this->description = description;
    this->price = price;
}

string MenuItem::getName()
{
    return name;
}

string MenuItem::getDescription()
{
    return description;
}

double MenuItem::getPrice()
{
    return price;
}

void MenuItem::printMenuItem(ostream& out) const
{
    out << "Name: " << description << ", Price: $" << price << endl;
}

ostream& operator<<(ostream& out, const MenuItem& item)
{
    item.printMenuItem(out);
    return out;
}

istream& operator>>(istream& in, MenuItem& item)
{
    in.ignore();
    string name, desccription;
    double price;
    cout << "Enter name: ";
    getline(in, name);
    cout << "Enter description: ";
    getline(in, desccription);
    cout << "Enter price: ";
    while (true) {
        cin >> price;
        if (cin.fail() || price < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a positive number.\n";
            cout << "Enter price again: ";
        } else {
            char extra;
            cin.get(extra);
            if (extra != '\n') {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a positive number.\n";
                cout << "Enter price again: ";
            } else {
                break;
            }
        }
    }
    item.setMenuItem(name, desccription, price);
    return in;
}