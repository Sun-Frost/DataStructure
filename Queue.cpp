/* Queue.cpp class that defines the methods in Queue.h */

#include "Queue.h"
using namespace std;


Queue::Queue()
    : myFront(0), myBack(0) {
}

Queue::Queue(const Queue &original) {
    myFront = myBack = 0;
    if (!original.empty()) {
        myFront = myBack = new Node(original.front());

        NodePointer origPtr = original.myFront->next;
        while (origPtr != 0) {
            myBack->next = new Node(origPtr->data);
            myBack = myBack->next;
            origPtr = origPtr->next;
        }
    }
}

Queue::~Queue() {
    NodePointer prev = myFront, ptr;
    while (prev != 0) {
        ptr = prev->next;
        delete prev;
        prev = ptr;
    }
}

const Queue &Queue::operator=(const Queue &original) {
    if (this != &original) {
        this->~Queue();
        if (original.empty())
            myFront = myBack = 0;
        else {
            myFront = myBack = new Node(original.front());
            NodePointer oriPtr = original.myFront->next;
            while (oriPtr != 0) {
                myBack->next = new Node(oriPtr->data);
                myBack = myBack->next;
                oriPtr = oriPtr->next;
            }
        }
    }
    return *this;
}

bool Queue::empty() const {
    if (myFront == myBack && myBack == nullptr) {
        return true;
    }
    return false;
}

void Queue::enqueue(const QueueElement &value) {
    NodePointer newptr = new Node(value);

    if (empty()) {
        myFront = myBack = newptr;
    } else {
        myBack->next = newptr;
        myBack = newptr;
    }
}

bool Queue::dequeue() {
    if (!empty()) {
        Node *ptrToDequeue = myFront;

        if (myFront == myBack) {
            myFront = myBack = nullptr;
        } else {
            myFront = myFront->next;
        }

        delete ptrToDequeue;
        return true;
    } else {
        cerr << "Queue is empty, cannot dequeue\n";
        return false;
    }
}

QueueElement Queue::front() const {
    if (!empty())
        return (myFront->data);
    else {
        cerr << "Queue is empty, returning garbage\n";
        List garbageList;
        Order garbage("", garbageList);

        return garbage;
    }
}

int Queue::size() const {
    int count = 0;
    if (!empty()) {
        NodePointer ptr = myBack;
        while (ptr != nullptr) {
            count++;
            ptr = ptr->next;
        }
    }
    return count;
}

void Queue::display(ostream &out) const {
    NodePointer ptr = myFront;
    int count = 1;

    if (ptr == nullptr) {
        out << "---No Active Orders---" << endl;
        return;
    }

    out << "---Active Orders---" << endl;

    while (ptr != nullptr) {
        out << "Order ID: " << count << ", Customer: " << ptr->data.getCustomer() << endl;
        out << ptr->data << endl;
        count++;
        ptr = ptr->next;
    }
}


ostream &operator<<(ostream &out, const Queue &orders) {
    orders.display(out);
    return out;
}
