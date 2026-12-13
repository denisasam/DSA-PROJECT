#pragma once

#include <string>
#include "Models.h"
#include "OrderManager.h"

class TransactionManager {
public:
    TransactionManager();
    ~TransactionManager();

    // Do not allow copying this list, to avoid deleting the same data twice
    TransactionManager(const TransactionManager&) = delete;
    TransactionManager& operator=(const TransactionManager&) = delete;

    // Complete an order: remove it from the queue and save it here
    void finalizeOrder(OrderQueue& queue);

    // Used by the search, view and report parts
    TransactionNode* getHead() const;
    int getCount() const;

private:
    TransactionNode* head;
    TransactionNode* tail;
    int nextTransactionID;
    int count;

    int addTransaction(const Order& order);     
};
