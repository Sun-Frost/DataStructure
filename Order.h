/*-- Order.h --------------------------------------------------------------

  This header file defines the Order class, which represents a customer's order.
  Basic operations:
    - Constructor: Creates an order with customer details and a list of items.
    - setCustomer: Sets the customer's name.
    - setStatus: Updates the order status (pending or completed).
    - getCustomer: Retrieves the customer's name.
    - getStatus: Retrieves the order's status (pending or completed).
    - getTotalPrice: Calculates and retrieves the total price of all items.
    - getOrderItems: Retrieves the list of items in the order.
    - displayOrder: Displays the order's details, including items and status.
    - << operator: Outputs the order details to a stream.
--------------------------------------------------------------------------*/

#include "List.h"
#ifndef ORDER_H
#define ORDER_H

class Order {
public:
    /** Constructor **/
    Order(string customer, List &items);
    /*----------------------------------------------------------------------
      Constructs an Order object.
      Precondition: customer is a valid string, and items is a valid List.
      Postcondition: Initializes the order with the given customer and items,
          and sets the order's status to "pending" (false).
    ----------------------------------------------------------------------*/

    /** Set the customer's name **/
    void setCustomer(string customer);
    /*----------------------------------------------------------------------
      Updates the customer's name for the order.
      Precondition: customer is a valid string.
      Postcondition: Sets the customer name to the specified value.
    ----------------------------------------------------------------------*/

    /** Set the order status **/
    void setStatus(bool status);
    /*----------------------------------------------------------------------
      Updates the status of the order.
      Precondition: status is a boolean value (false = pending, true = completed).
      Postcondition: Sets the order's status to the specified value.
    ----------------------------------------------------------------------*/

    /** Get the customer's name **/
    string getCustomer();
    /*----------------------------------------------------------------------
      Retrieves the customer's name for the order.
      Precondition: None.
      Postcondition: Returns the name of the customer as a string.
    ----------------------------------------------------------------------*/

    /** Get the order status **/
    bool getStatus();
    /*----------------------------------------------------------------------
      Retrieves the order's current status.
      Precondition: None.
      Postcondition: Returns true if the order is completed, otherwise false.
    ----------------------------------------------------------------------*/

    /** Calculate the total price of all items **/
    double getTotalPrice();
    /*----------------------------------------------------------------------
      Calculates and retrieves the total price of all items in the order.
      Precondition: The order contains valid items in the List.
      Postcondition: Returns the sum of the prices of all items in the order.
    ----------------------------------------------------------------------*/

    /** Get the list of items in the order **/
    List getOrderItems();
    /*----------------------------------------------------------------------
      Retrieves the list of items in the order.
      Precondition: None.
      Postcondition: Returns a List object containing all items in the order.
    ----------------------------------------------------------------------*/

    /** Display the order details **/
    void displayOrder(ostream &out) const;
    /*----------------------------------------------------------------------
      Displays the order's details, including all items and their prices, and
      the order status (Pending or Completed).
      Precondition: out is a valid ostream object.
      Postcondition: Outputs the order's details to the provided stream.
    ----------------------------------------------------------------------*/

private:
    string customer;  // The customer's name.
    List orderItems;  // A list of items in the order.
    bool status;      // Order status: false = pending, true = completed.
};

/** Output operator **/
ostream &operator<<(ostream &out, const Order &order);
/*----------------------------------------------------------------------
  Outputs the details of the order using the << operator.
  Precondition: order is a valid Order object, and out is a valid ostream.
  Postcondition: The order's details are written to the stream.
----------------------------------------------------------------------*/

#endif // ORDER_H
