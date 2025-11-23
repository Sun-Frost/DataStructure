/* Stack.cpp class that defines the methods in Stack.h */

using namespace std;
#include "Stack.h"

Stack::Stack()
    : myTop(0), totalRevenue(0) {
}


Stack::Stack(const Stack &original) {
    myTop = 0;
    totalRevenue = original.totalRevenue;
    if (!original.empty()) {
        myTop = new Node(original.top());

        NodePointer lastPtr = myTop,
                origPtr = original.myTop->next;

        while (origPtr != 0) {
            lastPtr->next = new Stack::Node(origPtr->data);
            lastPtr = lastPtr->next;
            origPtr = origPtr->next;
        }
    }
}

Stack::~Stack() {
    NodePointer currPtr = myTop;
    NodePointer nextPtr;
    while (currPtr != nullptr) {
        nextPtr = currPtr->next;
        delete currPtr;
        currPtr = nextPtr;
    }
}

const Stack &Stack::operator=(const Stack &original) {
    if (this != &original)
    {
        this->~Stack();
        if (original.empty()) {
            myTop = 0;
            totalRevenue = 0;
        } else {
            myTop = new Node(original.top());

            NodePointer lastPtr = myTop;
            NodePointer oriPtr = original.myTop->next;

            while (oriPtr != 0) {
                lastPtr->next = new Node(oriPtr->data);
                lastPtr = lastPtr->next;
                oriPtr = oriPtr->next;
            }
            totalRevenue = original.totalRevenue;
        }
    }
    return *this;
}

bool Stack::empty() const {
    return (myTop == 0);
}

void Stack::push(StackElement &order)
{
    order.setStatus(!order.getStatus());
    NodePointer newPtr = new Node(order);
    newPtr->next = myTop;
    myTop = newPtr;
    totalRevenue += order.getTotalPrice();
}

void Stack::pop() {
    if (!empty()) {
        NodePointer ptr = myTop;
        myTop = myTop->next;
        delete ptr;
    } else
        cerr << "\nStack is empty, can't remove a value\n";
}

ostream &operator<<(ostream &out, const Stack &orders) {
    orders.display(out);
    return out;
}

StackElement Stack::top() const {
    if (!empty())
        return (myTop->data);
    cerr << "\nStack is empty, returning garbage\n";
    List garbageList;
    Order garbage("", garbageList);

    return garbage;
}

double Stack::getTotalRevenue() const {
    return totalRevenue;
}

void Stack::saveToFile(const string &filename) {
    ofstream outFile(filename);

    if (!outFile) {
        cerr << "\nError opening file for writing.\n";
        return;
    }

    outFile << "---Completed Orders---" << endl;

    int count = 1;

    while (!empty()) {
        StackElement order = top();
        outFile << "Order ID: " << count << ", Customer: " << order.getCustomer() << endl;
        outFile << order << endl;
        pop();
        count++;
    }

    outFile << "Total Revenue: " << totalRevenue << endl;

    outFile.close();
}


void Stack::display(ostream &out) const {
    NodePointer ptr;
    int count = 1;
    out << "---Completed Orders---" << endl;
    for (ptr = myTop; ptr != nullptr; ptr = ptr->next) {
        out << "Order ID: " << count << ", Customer: " << ptr->data.getCustomer() << endl;
        out << ptr->data << endl;
        count++;
    }
}
