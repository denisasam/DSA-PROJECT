#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "TransactionManager.h"

using namespace std;

static void discardLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Ask for an order ID (0 means go back).
// Keep asking until the user types a whole number.
// The Enter key is left behind because main() clears it.
static int readOrderID() {
    int id = 0;
    while (true) {
        cout << "Order ID to finalize (0 to go back): ";
        if (cin >> id && id >= 0 && (cin.peek() == '\n' || cin.peek() == EOF)) {
            return id;
        }
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        discardLine();
        cout << "[!] Invalid input. Please enter a whole number." << endl;
    }
}

// Ask if the customer got the order. Only y or n is accepted.
static bool confirmReceived() {
    string answer;
    while (true) {
        cout << "Has the customer received this order? (y/n): ";
        if (!(cin >> answer)) {
            return false;
        }
        if (cin.peek() == '\n' || cin.peek() == EOF) {
            if (answer == "y" || answer == "Y") return true;
            if (answer == "n" || answer == "N") return false;
        }
        discardLine();
        cout << "[!] Please enter y or n." << endl;
    }
}

TransactionManager::TransactionManager()
    : head(nullptr), tail(nullptr), nextTransactionID(5001), count(0) {}

// Delete every node to free the memory
TransactionManager::~TransactionManager() {
    while (head != nullptr) {
        TransactionNode* temp = head;
        head = head->next;
        delete temp;
    }
}

TransactionNode* TransactionManager::getHead() const {
    return head;
}

int TransactionManager::getCount() const {
    return count;
}

// Add the new transaction at the end of the list,
// so the IDs stay in order (smallest to biggest)
int TransactionManager::addTransaction(const Order& order) {
    TransactionNode* node = new TransactionNode();
    node->data.transactionID = nextTransactionID++;
    node->data.order = order;
    node->next = nullptr;

    if (head == nullptr) {      // list is empty
        head = tail = node;
    } else {                    // link it after the last node
        tail->next = node;
        tail = node;
    }
    count++;
    return node->data.transactionID;
}

void TransactionManager::finalizeOrder(OrderQueue& queue) {
    cout << "======Finalize order======" << endl;

    if (queue.isEmpty()) {
        cout << "[!] There are no pending orders to finalize." << endl;
        return;
    }
    // Show the orders so the user can choose one
    queue.displayAllOrders();

    int id = readOrderID();
    if (id == 0) {
        return;
    }

    // Check that the order exists and is still pending
    OrderNode* target = queue.findOrderByID(id);
    if (target == nullptr) {
        cout << "[!] Order ID " << id << " not found." << endl;
        return;
    }
    if (target->data.status != "Pending") {
        cout << "[!] Only pending orders can be finalized." << endl;
        return;
    }

    // Show the order and ask the user to confirm
    queue.displaySingleOrder(target->data);
    if (!confirmReceived()) {
        cout << "Order #" << id << " is still pending." << endl;
        return;
    }

    // Remove the order from the queue and save it as completed
    Order completed;
    if (!queue.removeOrderNode(id, completed)) {
        cout << "[!] Could not finalize order #" << id << "." << endl;
        return;
    }
    completed.status = "Completed";
    int transactionID = addTransaction(completed);

    // Show the result
    cout << "\n[+] Order #" << id << " completed." << endl;
    cout << "    Transaction ID: " << transactionID << endl;
    cout << "    Device        : " << completed.deviceType << endl;
    cout << "    Total charge  : RM " << fixed << setprecision(2)
         << completed.estimatedCost << endl;
}
