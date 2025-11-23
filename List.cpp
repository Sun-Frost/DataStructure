/* List.cpp class that defines the methods in List.h */

#include <cassert>
#include <new>
#include <string>
using namespace std;

#include "List.h"

// Utility Functions for the List.cpp class

// The method changes a string to lower case.
// Purpose: IN-SENSITIVE case to insert and delete

string toLowerCase(const string &str) {
    string result = str;
    for (int i = 0; i < result.size(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + ('a' - 'A');
        }
    }
    return result;
}

// The method checks if a MenuItem item exists in a list.

bool itemExists(List &list, ElementType item) {
    string itemName = toLowerCase(item.getName());
    string itemDescription = toLowerCase(item.getDescription());
    for (int i = 0; i < list.size(); i++) {
        string tempName = toLowerCase(list.getMenuItem(i).getName());
        if ( tempName == itemName) {
            string tempDescription = toLowerCase(list.getMenuItem(i).getDescription());
            if ( tempDescription== itemDescription) {
                return true;
            }
        }
    }
    return false;
}

// The method returns the position of a MenuItem item in a list to insert it.

int posToInsert(List &list, ElementType item) {
    string itemName = toLowerCase(item.getName());
    for (int i = 0; i < list.size(); i++) {
        string tempName = toLowerCase(list.getMenuItem(i).getName());
        if (tempName == itemName) {
            return i;
        }
    }
    return -1;
}

// The method returns the position of a MenuItem item in a list to delete it.


int posToDeleteByName(List &list, string name, string description) {
    name = toLowerCase(name);
    description = toLowerCase(description);
    for (int i = 0; i < list.size(); i++) {
        string tempName = toLowerCase(list.getMenuItem(i).getName());
        if (tempName == name) {
            string tempDescription = toLowerCase(list.getMenuItem(i).getDescription());
            if (tempDescription == description) {
                return i;
            }
        }
    }
    return -1;
}


List::List()
    : mySize(0), myCapacity(100) {
    myList = new(nothrow) ElementType[myCapacity];
    assert(myList != nullptr);
}

List::List(const List &origMenu)
    : mySize(origMenu.mySize), myCapacity(origMenu.myCapacity) {
    myList = new(nothrow) ElementType[myCapacity];

    if (myList != nullptr)
        for (int i = 0; i < mySize; i++)
            myList[i] = origMenu.myList[i];
    else {
        cerr << "Inadequate memory.\n";
        exit(1);
    }
}

List::~List() {
    delete [] myList;
}

//--- Definition of assignment operator
const List &List::operator=(const List &right) {
    if (this != &right)
    {
        if (myCapacity != right.myCapacity) {
            delete[] myList;
            myCapacity = right.myCapacity;
            myList = new(nothrow) ElementType[myCapacity];

            if (myList == nullptr)
            {
                cerr << "Inadequate memory.\n";
                exit(1);
            }
        }
        mySize = right.mySize;
        for (int i = 0; i < mySize; i++)
            myList[i] = right.myList[i];
    }
    return *this;
}

bool List::empty() const {
    return mySize == 0;
}

bool List::insertMenuItem(ElementType item) {
    int pos = posToInsert(*this, item);
    if (pos == -1) {
        pos = mySize;
    }

    if (!itemExists(*this, item)) {
        if (mySize == myCapacity) {
            ElementType *newMenu = new(nothrow) ElementType[myCapacity * 2];
            if (newMenu == nullptr) {
                cerr << "Inadequate memory.\n";
            } else {
                for (int i = 0; i < mySize; i++) {
                    newMenu[i] = myList[i];
                }
                delete[] myList;
                myCapacity *= 2;
                myList = newMenu;
            }
        }
        if (pos != mySize) {
            for (int i = mySize; i > pos; i--)
                myList[i] = myList[i - 1];
        }
        // Now insert item at position pos and increase list size
        myList[pos] = item;
        mySize++;
        return true;
    } else {
        cout << "Item already exists in the menu.\n";
        return false;
    }
}


void List::insertMenuItemToOrder(List & menu, ElementType item){
    if( itemExists(menu, item) ) {
        if (mySize == myCapacity) {
            ElementType *newOrder = new(nothrow) ElementType[myCapacity * 2];
            if (newOrder == nullptr) {
                cerr << "Inadequate memory.\n";
            } else {
                for (int i = 0; i < mySize; i++) {
                    newOrder[i] = myList[i];
                }
                delete[] myList;
                myCapacity *= 2;
                myList = newOrder;
            }
        }
        myList[mySize] = item;
        mySize++;
    } else {
        cout << "Item does not exist in the menu.\n";
    }
}

void List::deleteMenuItem(int pos) {
    if (mySize == 0) {
        cerr << "List is empty\n";
        return;
    }
    if (pos < 0 || pos >= mySize) {
        cerr << "Item does not exist" << endl;
        return;
    }


    for (int i = pos; i < mySize; i++)
        myList[i] = myList[i + 1];

    mySize--;
    cout << "---> Item deleted successfully.\n";

    if (mySize <= myCapacity / 2) {
        ElementType *newMenu = new(nothrow) ElementType[myCapacity / 2];
        if (newMenu == nullptr) {
            cerr << "Inadequate memory.\n";
        } else {
            for (int i = 0; i < mySize; i++) {
                newMenu[i] = myList[i];
            }
            delete[] myList;
            myCapacity /= 2;
            myList = newMenu;
        }
    }
}

void List::deleteMenuItemByName(string name, string description) {
    int pos = posToDeleteByName(*this, name, description);
    deleteMenuItem(pos);
}


ElementType List::getMenuItem(int pos) const {
    if (pos < 0 || pos > mySize) {
        cerr << "Illegal location to get the menu item." << pos;
        return ElementType();
    }
    return myList[pos];
}


bool List::resetMenu() {
    delete[] myList;
    myList = new(nothrow) ElementType[myCapacity];
    if (!myList) {
        cerr << "Inadequate memory.\n";
        return false;
    }
    mySize = 0;
    return true;
}

int List::size() const {
    return mySize;
}

void List::displayMenu(ostream &out) const {
    if (!empty()) {
        out << "--- Menu Items ---" << endl;
        for (int i = 0; i < mySize; i++) {
            out << "ID: " << i + 1 << ", ";
            myList[i].printMenuItem(out);
        }
        cout << endl;
    } else {
        cerr << "Empty list!" << endl;
    }
}

ostream &operator<<(ostream &out, const List &menu) {
    menu.displayMenu(out);
    return out;
}