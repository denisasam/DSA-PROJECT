#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "TransactionManager.h"

using namespace std;

// Throws away the rest of the current input line
static void discardLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads an order ID. Returns 0 if the user wants to go back.
// The final newline is left in the buffer because main() removes it.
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

// Asks a yes/no question and only accepts y or n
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

// Frees every node in the list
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

// Inserts at the end so the list stays sorted by transaction ID
int TransactionManager::addTransaction(const Order& order) {
    TransactionNode* node = new TransactionNode();
    node->data.transactionID = nextTransactionID++;
    node->data.order = order;
    node->next = nullptr;

    if (head == nullptr) {
        head = tail = node;
    } else {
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
    queue.displayAllOrders();

    int id = readOrderID();
    if (id == 0) {
        return;
    }

    OrderNode* target = queue.findOrderByID(id);
    if (target == nullptr) {
        cout << "[!] Order ID " << id << " not found." << endl;
        return;
    }
    if (target->data.status != "Pending") {
        cout << "[!] Only pending orders can be finalized." << endl;
        return;
    }

    queue.displaySingleOrder(target->data);
    if (!confirmReceived()) {
        cout << "Order #" << id << " is still pending." << endl;
        return;
    }

    // Take the order out of the queue, then record it as completed
    Order completed;
    if (!queue.removeOrderNode(id, completed)) {
        cout << "[!] Could not finalize order #" << id << "." << endl;
        return;
    }
    completed.status = "Completed";
    int transactionID = addTransaction(completed);

    cout << "\n[+] Order #" << id << " completed." << endl;
    cout << "    Transaction ID: " << transactionID << endl;
    cout << "    Device        : " << completed.deviceType << endl;
    cout << "    Total charge  : RM " << fixed << setprecision(2)
         << completed.estimatedCost << endl;
}
