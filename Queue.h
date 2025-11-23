/*-- Queue.h -------------------------------------------------------------

  This header file defines a Queue data type.
  Basic operations:
    constructor:  Constructs an empty queue
    copy constructor: Creates a copy of an existing queue
    destructor:    Deallocates memory used by the queue
    assignment operator: Assigns one queue to another
    empty:         Checks if a queue is empty
    enqueue:       Modifies a queue by adding a value at the back
    dequeue:       Modifies a queue by removing the value at the front
    front:         Accesses the value at the front of the queue; leaves queue unchanged
    size:          Returns the number of elements in the queue
    display:       Displays all the queue elements
    operator<<:    Outputs the queue contents using ostream
    Note: Execution terminates if memory isn't available for a queue element.
---------------------------------------------------------------------------*/

#include <iostream>
#include "Order.h"
#ifndef QUEUE
#define QUEUE

using namespace std;

typedef Order QueueElement;

class Queue
{
public:
    Queue();
    /*-----------------------------------------------------------------------
      Construct a Queue object.

      Precondition:  None.
      Postcondition: An empty Queue object has been constructed.
          (myFront and myBack are initialized to null pointers).
    -----------------------------------------------------------------------*/

    Queue(const Queue& original);
    /*-----------------------------------------------------------------------
      Copy Constructor

      Precondition:  original is the queue to be copied and is received
          as a const reference parameter.
      Postcondition: A copy of original has been constructed.
          Each element in original has been copied to the new queue.
    -----------------------------------------------------------------------*/

    ~Queue();
    /*-----------------------------------------------------------------------
      Class destructor

      Precondition:  None.
      Postcondition: The linked list in the queue has been deallocated.
          All dynamically allocated memory used by the queue is freed.
    -----------------------------------------------------------------------*/

    const Queue& operator=(const Queue& rightHandSide);
    /*-----------------------------------------------------------------------
      Assignment Operator

      Precondition:  rightHandSide is the queue to be assigned and is
          received as a const reference parameter.
      Postcondition: The current queue becomes a copy of rightHandSide
          and a reference to it is returned. Any existing data in the
          current queue is deallocated.
    -----------------------------------------------------------------------*/

    bool empty() const;
    /*-----------------------------------------------------------------------
      Check if queue is empty.

      Precondition:  None.
      Postcondition: Returns true if queue is empty and false otherwise.
    -----------------------------------------------------------------------*/

    void enqueue(const QueueElement& value);
    /*-----------------------------------------------------------------------
      Add a value to a queue.

      Precondition:  value is to be added to this queue.
      Postcondition: value is added at the back of the queue.
          If the queue is empty, value becomes the front element.
    -----------------------------------------------------------------------*/

    bool dequeue();
    /*-----------------------------------------------------------------------
      Remove value at the front of the queue (if any).

      Precondition:  None.
      Postcondition: If the queue is nonempty, the value at the front
          of the queue is removed, and true is returned. If the queue
          is empty, an error message is displayed, and false is returned.
    -----------------------------------------------------------------------*/

    QueueElement front() const;
    /*-----------------------------------------------------------------------
      Retrieve the value at the front of the queue (if any).

      Precondition:  None.
      Postcondition: If the queue is nonempty, the value at the front
          of the queue is returned. If the queue is empty, an error
          message is displayed, and a "garbage value" is returned.
    -----------------------------------------------------------------------*/

    int size() const;
    /*-----------------------------------------------------------------------
      Determine the number of elements in the queue.

      Precondition:  None.
      Postcondition: Returns the number of elements in the queue.
    -----------------------------------------------------------------------*/

    void display(ostream& out) const;
    /*-----------------------------------------------------------------------
      Display values stored in the queue.

      Precondition:  ostream out is open.
      Postcondition: Queue's contents, from back to front, have been
          output to out. Each element is displayed along with its order
          ID and customer information.
    -----------------------------------------------------------------------*/

private:
    class Node
    {
    public:
        QueueElement data;
        Node* next;

        Node(QueueElement value, Node* link = 0)
        /*-------------------------------------------------------------------
          Construct a Node object.

          Precondition:  value and link are received.
          Postcondition: A Node has been constructed with value in its
              data part and its next part set to link (default is 0).
         ------------------------------------------------------------------*/
            : data(value), next(link)
        {
        }
    };

    typedef Node* NodePointer;

    NodePointer myFront, myBack;
};

ostream& operator<<(ostream& out, const Queue& orders);
/*---------------------------------------------------------------------------
  Output the contents of the queue.

  Precondition:  ostream out is open.
  Postcondition: The queue's contents are output to out in the format
      defined by the display function.
---------------------------------------------------------------------------*/

#endif
