/*-- List.h --------------------------------------------------------------

  This header file defines the data type List for processing lists.
  Basic operations are:
     Constructor: Create a new list.
     Destructor: Free memory used by the list.
     Copy constructor: Create a copy of an existing list.
     Assignment operator: Assign one list to another.
     empty: Check if the list is empty.
     insertMenuItem: Insert a new menu item into the menu.
     insertMenuItemToOrder: Add a menu item to the order.
     deleteMenuItem: Remove a menu item by its position.
     deleteMenuItemByName: Remove a menu item by its name and description.
     getMenuItem: Retrieve a menu item by its position.
     resetMenu: Reset the menu by clearing all items.
     size: Get the number of items in the list.
     displayMenu: Display the list of menu items.
     << : Output operator for displaying the list.
-------------------------------------------------------------------------*/

#include <iostream>
#include "MenuItem.h"

#ifndef LIST
#define LIST

typedef MenuItem ElementType;

class List {
public:
    /*** Function Members ***/

    /** Class constructor **/
    List();
    /*----------------------------------------------------------------------
      Constructs an empty List object with default capacity of 100.
      Postcondition: mySize is set to 0, and memory is allocated for a
          dynamic array with a capacity of 100.
    -----------------------------------------------------------------------*/

    /** Copy constructor **/
    List(const List &origList);
    /*----------------------------------------------------------------------
      Constructs a copy of an existing List object.
      Precondition: origList is a valid List object.
      Postcondition: A new List object is created with the same content
          as origList.
    -----------------------------------------------------------------------*/

    /** Class destructor **/
    ~List();
    /*----------------------------------------------------------------------
      Destroys the List object and frees memory allocated for the dynamic array.
      Postcondition: Memory for the dynamic array is deallocated.
    -----------------------------------------------------------------------*/

    /** Assignment operator **/
    const List &operator=(const List &right);
    /*----------------------------------------------------------------------
      Assigns a copy of the right-hand side List object to the current object.
      Precondition: right is a valid List object.
      Postcondition: The current object is updated to be a copy of right.
    -----------------------------------------------------------------------*/

    /** empty operation **/
    bool empty() const;
    /*----------------------------------------------------------------------
      Checks if the list is empty.
      Postcondition: Returns true if mySize is 0, otherwise false.
    -----------------------------------------------------------------------*/

    /** insertMenuItem **/
    bool insertMenuItem(ElementType item);
    /*----------------------------------------------------------------------
      Inserts a menu item into the menu at the appropriate position based
          on its name.
      Precondition: item is a valid ElementType object.
      Postcondition: item is inserted into the menu, maintaining order,
          if it does not already exist. Resizes the array if necessary.
          Returns true if inserted, otherwise false.
    -----------------------------------------------------------------------*/

    /** insertMenuItemToOrder **/
    void insertMenuItemToOrder(List& menu, ElementType item);
    /*----------------------------------------------------------------------
      Adds a menu item to the end of the list without checking for duplicates.
      Precondition: item is a valid ElementType object.
      Postcondition: item is added to the end of the list. Resizes the array
          if necessary.
    -----------------------------------------------------------------------*/

    /** deleteMenuItem **/
    void deleteMenuItem(int pos);
    /*----------------------------------------------------------------------
      Deletes a menu item from the list at the given position.
      Precondition: pos is a valid index in the list.
      Postcondition: The item at position pos is removed. Resizes the array
          if necessary.
    -----------------------------------------------------------------------*/

    /** deleteMenuItemByName **/
    void deleteMenuItemByName(string name, string description);
    /*----------------------------------------------------------------------
      Deletes a menu item from the list by matching its name and description.
      Precondition: name and description match an existing menu item.
      Postcondition: The first matching item is removed from the list.
    -----------------------------------------------------------------------*/

    /** getMenuItem **/
    ElementType getMenuItem(int pos) const;
    /*----------------------------------------------------------------------
      Retrieves a menu item from the list at the given position.
      Precondition: pos is a valid index in the list.
      Postcondition: Returns the ElementType object at position pos.
    -----------------------------------------------------------------------*/

    /** resetMenu **/
    bool resetMenu();
    /*----------------------------------------------------------------------
      Resets the menu by clearing all items and reallocating memory.
      Postcondition: All items in the list are removed, and the list is
          reset to its initial capacity.
    -----------------------------------------------------------------------*/

    /** size operation **/
    int size() const;
    /*----------------------------------------------------------------------
      Returns the current size of the list.
      Postcondition: Returns the number of items in the list (mySize).
    -----------------------------------------------------------------------*/

    /** displayMenu **/
    void displayMenu(ostream &out) const;
    /*----------------------------------------------------------------------
      Displays the list of menu items.
      Precondition: out is a valid ostream object.
      Postcondition: Outputs the details of each menu item in the list.
    -----------------------------------------------------------------------*/

private:
    /*** Data Members ***/
    int mySize;             // Current size of the list.
    int myCapacity;         // Capacity of the dynamic array.
    ElementType *myList;      // Pointer to the dynamic array.

}; //--- end of List class

//------ Prototype of output operator
ostream &operator<<(ostream &out, const List &aList);
/*----------------------------------------------------------------------
  Outputs the list using the << operator.
  Precondition: aList is a valid List object.
  Postcondition: The list is output to the provided ostream object.
----------------------------------------------------------------------*/

#endif
