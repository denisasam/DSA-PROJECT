#pragma once

#include <string>
#include "Models.h"

using namespace std;

// Forward declaration from Models.cpp
double calculatePrice(string device, string priority, string quality);

class OrderQueue {
private:
    OrderNode* front;
    OrderNode* rear;
    int nextOrderID;

public:
    OrderQueue();
    ~OrderQueue();

    // Prevent shallow copies of raw linked-list pointers (avoids double-free crashes)
    OrderQueue(const OrderQueue&) = delete;
    OrderQueue& operator=(const OrderQueue&) = delete;

    // Queue utility & accessors (for SearchView, TransactionManager & ReportSorting)
    int getNextID();
    bool isEmpty() const;
    int getCount() const;
    OrderNode* getFront() const;
    OrderNode* findOrderByID(int id) const;
    bool removeOrderNode(int id, Order& removedOrder);

    // Core order operations (Add, View, Edit, Cancel)
    void enqueue(Order newOrder);
    void displayAllOrders() const;
    void displaySingleOrder(const Order& order) const;
    bool editOrder(int id);
    bool cancelOrder(int id);
};
