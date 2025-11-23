/*-- Stack.h --------------------------------------------------------------

  This header file defines the Stack data type using a linked list.
  Basic operations:
    - Constructor: Constructs an empty stack.
    - Copy constructor: Constructs a new stack as a copy of an existing stack.
    - Destructor: Deallocates the memory used by the stack.
    - Assignment operator: Assigns one stack to another.
    - empty: Checks if the stack is empty.
    - push: Adds a new order to the top of the stack and updates the total revenue.
    - pop: Removes the top order from the stack.
    - top: Retrieves the top order without removing it from the stack.
    - getTotalRevenue: Retrieves the total revenue from all orders.
    - saveToFile: Saves the stack's contents and total revenue to a file.
    - display: Displays all stack elements.
    - << operator: Outputs the stack contents to a stream.
--------------------------------------------------------------------------*/

#include <fstream>
using namespace std;
#include "Order.h"

#ifndef STACK
#define STACK

typedef Order StackElement;

class Stack {
public:
    /***** Function Members *****/

    /** Constructor **/
    Stack();
    /*----------------------------------------------------------------------
      Constructs an empty Stack object.
      Precondition: None.
      Postcondition: Initializes myTop to nullptr and totalRevenue to 0.
    ----------------------------------------------------------------------*/

    /** Copy constructor **/
    Stack(const Stack &original);
    /*----------------------------------------------------------------------
      Constructs a copy of an existing Stack object.
      Precondition: original is a valid Stack object.
      Postcondition: Creates a deep copy of the original stack, duplicating
          all nodes and preserving the totalRevenue.
    ----------------------------------------------------------------------*/

    /** Destructor **/
    ~Stack();
    /*----------------------------------------------------------------------
      Destroys the Stack object and deallocates memory used by the linked list.
      Precondition: None.
      Postcondition: All dynamically allocated memory is freed.
    ----------------------------------------------------------------------*/

    /** Assignment operator **/
    const Stack &operator=(const Stack &rightHandSide);
    /*----------------------------------------------------------------------
      Assigns one stack to another.
      Precondition: rightHandSide is a valid Stack object.
      Postcondition: The current stack becomes a deep copy of rightHandSide,
          and its previous content is deallocated.
    ----------------------------------------------------------------------*/

    /** Check if stack is empty **/
    bool empty() const;
    /*----------------------------------------------------------------------
      Checks if the stack is empty.
      Precondition: None.
      Postcondition: Returns true if myTop is nullptr, otherwise false.
    ----------------------------------------------------------------------*/

    /** Push an order onto the stack **/
    void push(StackElement &order);
    /*----------------------------------------------------------------------
      Adds a new order to the top of the stack.
      Precondition: order is a valid StackElement object.
      Postcondition: The order is added to the top of the stack, and
          totalRevenue is updated to include the order's total price.
    ----------------------------------------------------------------------*/

    /** Pop the top order from the stack **/
    void pop();
    /*----------------------------------------------------------------------
      Removes the top order from the stack.
      Precondition: Stack is not empty.
      Postcondition: The top node is removed from the stack. If the stack is
          empty, an error message is displayed.
    ----------------------------------------------------------------------*/

    /** Retrieve the top order **/
    StackElement top() const;
    /*----------------------------------------------------------------------
      Retrieves the top order without removing it.
      Precondition: Stack is not empty.
      Postcondition: Returns the top order. If the stack is empty, an error
          message is displayed, and a "garbage value" is returned.
    ----------------------------------------------------------------------*/

    /** Retrieve total revenue **/
    double getTotalRevenue() const;
    /*----------------------------------------------------------------------
      Retrieves the total revenue from all orders.
      Precondition: None.
      Postcondition: Returns the totalRevenue value.
    ----------------------------------------------------------------------*/

    /** Save stack contents to a file **/
    void saveToFile(const string &fileName);
    /*----------------------------------------------------------------------
      Saves the stack's contents and total revenue to a file.
      Precondition: fileName is a valid string representing the file path.
      Postcondition: Writes the stack's contents (from top to bottom) and
          the totalRevenue to the specified file. If the file cannot be opened,
          an error message is displayed.
    ----------------------------------------------------------------------*/

    /** Display stack contents **/
    void display(ostream &out) const;
    /*----------------------------------------------------------------------
      Displays all stack elements.
      Precondition: out is a valid ostream object.
      Postcondition: Outputs the stack's contents, starting from the top.
    ----------------------------------------------------------------------*/

private:
    /*** Node class ***/
    class Node {
    public:
        StackElement data; // The order stored in the node.
        Node *next;        // Pointer to the next node in the stack.

        /** Node constructor **/
        Node(StackElement value, Node *link = 0)
            : data(value), next(link) {}
        /*------------------------------------------------------------------
          Constructs a Node object.
          Precondition: None.
          Postcondition: Initializes data with the provided value and next
              with the specified link (default is nullptr).
        ------------------------------------------------------------------*/
    };

    typedef Node *NodePointer;

    NodePointer myTop;      // Pointer to the top node in the stack.
    double totalRevenue;    // Total revenue from all orders in the stack.
};

/** Output operator **/
ostream &operator<<(ostream &out, const Stack &orders);
/*----------------------------------------------------------------------
  Outputs the stack contents using the << operator.
  Precondition: orders is a valid Stack object, and out is a valid ostream.
  Postcondition: The stack's contents are displayed, starting from the top.
----------------------------------------------------------------------*/

#endif
