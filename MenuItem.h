/*-- MenuItem.h -----------------------------------------------------------

  This header file defines the MenuItem class, which represents a menu item
  in a restaurant or food ordering system.
  Basic operations:
    - No Argument Constructor: Initializes a MenuItem with default values.
    - Argument Constructor: Creates a MenuItem with specified values.
    - setMenuItem: Sets the name, description, and price of the MenuItem.
    - getName: Retrieves the name of the MenuItem.
    - getDescription: Retrieves the description of the MenuItem.
    - getPrice: Retrieves the price of the MenuItem.
    - printMenuItem: Displays the details of the MenuItem.
    - << operator: Outputs the MenuItem details to a stream.
    - >> operator: Inputs the MenuItem details from a stream.
--------------------------------------------------------------------------*/

#include <iostream>
using namespace std;

#ifndef MENUITEM_H
#define MENUITEM_H

class MenuItem {
public:
    /** No Argument Constructor **/
    MenuItem();
    /*----------------------------------------------------------------------
      Constructs a default MenuItem with an empty name and description, and
      a price of 0. Used primarily during the creation of a List.
      Precondition: None.
      Postcondition: A default MenuItem object is created.
    ----------------------------------------------------------------------*/

    /** Argument Constructor **/
    MenuItem(string name, string description, double price);
    /*----------------------------------------------------------------------
      Constructs a MenuItem object with the specified name, description,
      and price.
      Precondition: name and description are valid strings, and price is
          a non-negative double.
      Postcondition: A MenuItem object is created with the given values.
    ----------------------------------------------------------------------*/

    /** Set the MenuItem details **/
    void setMenuItem(string name, string description, double price);
    /*----------------------------------------------------------------------
      Sets the name, description, and price of the MenuItem.
      Precondition: name and description are valid strings, and price is
          a non-negative double.
      Postcondition: Updates the MenuItem with the specified values.
    ----------------------------------------------------------------------*/

    /** Get the name of the MenuItem **/
    string getName();
    /*----------------------------------------------------------------------
      Retrieves the name of the MenuItem.
      Precondition: None.
      Postcondition: Returns the name of the MenuItem as a string.
    ----------------------------------------------------------------------*/

    /** Get the description of the MenuItem **/
    string getDescription();
    /*----------------------------------------------------------------------
      Retrieves the description of the MenuItem.
      Precondition: None.
      Postcondition: Returns the description of the MenuItem as a string.
    ----------------------------------------------------------------------*/

    /** Get the price of the MenuItem **/
    double getPrice();
    /*----------------------------------------------------------------------
      Retrieves the price of the MenuItem.
      Precondition: None.
      Postcondition: Returns the price of the MenuItem as a double.
    ----------------------------------------------------------------------*/

    /** Display the MenuItem details **/
    void printMenuItem(ostream &out) const;
    /*----------------------------------------------------------------------
      Displays the MenuItem's details, including the name, description,
      and price.
      Precondition: out is a valid ostream object.
      Postcondition: Outputs the MenuItem's details to the provided stream.
    ----------------------------------------------------------------------*/

private:
    string name;        // The name of the menu item.
    string description; // A brief description of the menu item.
    double price;       // The price of the menu item.
};

/** Output operator **/
ostream &operator<<(ostream &out, const MenuItem &item);
/*----------------------------------------------------------------------
  Outputs the details of a MenuItem using the << operator.
  Precondition: item is a valid MenuItem object, and out is a valid ostream.
  Postcondition: The MenuItem's details are written to the stream.
----------------------------------------------------------------------*/

/** Input operator **/
istream &operator>>(istream &in, MenuItem &item);
/*----------------------------------------------------------------------
  Inputs the details of a MenuItem using the >> operator. Prompts the
  user to enter the name, description, and price of the item. Ensures
  that the input is valid and the price is non-negative.
  Precondition: in is a valid istream object.
  Postcondition: The MenuItem is updated with the input values.
----------------------------------------------------------------------*/

#endif // MENUITEM_H
