/* Order.cpp class that defines the methods in Order.h */

#include "Order.h"

Order::Order(string customer, List &items) {
    setCustomer(customer);
    orderItems = items;
    this->status= false;
}

void Order::setCustomer(string customer) {
    this->customer = customer;
}

void Order::setStatus(bool status) {
    this->status = status;
}
string Order::getCustomer() {
    return customer;
}

bool Order::getStatus() {
    return status;
}

double Order::getTotalPrice() {
    double totalPrice = 0;
    for(int i=0;i <orderItems.size();i++) {
        totalPrice+= orderItems.getMenuItem(i).getPrice();
    }
    return totalPrice;
}

List Order::getOrderItems() {
    return orderItems;
}

void Order::displayOrder(ostream &out) const {
    out<< "Items:\n";
    for(int i=0 ; i< orderItems.size(); i++) {
        out<<" - "<< orderItems.getMenuItem(i).getDescription()<<" ($" << orderItems.getMenuItem(i).getPrice()<<")\n";

    }
    out<<"Status: ";
    if(status) {
        out<< "Completed";
    }
    else {
        out<< "Pending";
    }
}

ostream& operator<<(ostream& out, const Order& order) {
    order.displayOrder(out);
    return out;
}



