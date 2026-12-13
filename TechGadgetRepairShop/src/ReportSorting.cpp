#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>
#include "ReportSorting.h"

using namespace std;

namespace {

struct DeviceSummary {
    string deviceType;
    int completedOrders;
    double totalIncome;
};

string toLowerCase(const string& text) {
    string out = text;
    transform(out.begin(), out.end(), out.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return out;
}

vector<DeviceSummary> aggregateByDeviceType(TransactionNode* head) {
    vector<DeviceSummary> summaries;

    for (TransactionNode* curr = head; curr != nullptr; curr = curr->next) {
        const string& device = curr->data.order.deviceType;
        double income = curr->data.order.estimatedCost;

        bool found = false;
        for (DeviceSummary& item : summaries) {
            if (toLowerCase(item.deviceType) == toLowerCase(device)) {
                item.completedOrders += 1;
                item.totalIncome += income;
                found = true;
                break;
            }
        }

        if (!found) {
            summaries.push_back(DeviceSummary{device, 1, income});
        }
    }

    return summaries;
}

// Merge Sort: sorts DeviceSummary alphabetically by deviceType (A -> Z)
void mergeByDevice(vector<DeviceSummary>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<DeviceSummary> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (toLowerCase(L[i].deviceType) <= toLowerCase(R[j].deviceType)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortByDevice(vector<DeviceSummary>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByDevice(arr, left, mid);
    mergeSortByDevice(arr, mid + 1, right);
    mergeByDevice(arr, left, mid, right);
}

// Quick Sort: sorts DeviceSummary by totalIncome descending (High -> Low)
int partitionByIncome(vector<DeviceSummary>& arr, int low, int high) {
    double pivot = arr[high].totalIncome;
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j].totalIncome >= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortByIncome(vector<DeviceSummary>& arr, int low, int high) {
    if (low >= high) return;
    int pi = partitionByIncome(arr, low, high);
    quickSortByIncome(arr, low, pi - 1);
    quickSortByIncome(arr, pi + 1, high);
}

void renderSummaryTable(const vector<DeviceSummary>& list,
                        const string& heading,
                        const string& algorithmUsed) {
    cout << "\n====================================================================\n";
    cout << "  " << heading << "\n";
    cout << "  Algorithm: " << algorithmUsed << "\n";
    cout << "====================================================================\n";

    if (list.empty()) {
        cout << "No completed transactions recorded yet.\n";
        cout << "====================================================================\n";
        return;
    }

    cout << left << setw(22) << "Device Type"
         << right << setw(18) << "Completed Orders"
         << right << setw(22) << "Total Income (RM)" << "\n";
    cout << "--------------------------------------------------------------------\n";

    int totalOrders = 0;
    double totalRevenue = 0.0;

    cout << fixed << setprecision(2);
    for (const DeviceSummary& item : list) {
        cout << left << setw(22) << item.deviceType
             << right << setw(18) << item.completedOrders
             << right << setw(22) << item.totalIncome << "\n";
        totalOrders += item.completedOrders;
        totalRevenue += item.totalIncome;
    }

    cout << "--------------------------------------------------------------------\n";
    cout << left << setw(22) << "TOTAL"
         << right << setw(18) << totalOrders
         << right << setw(22) << totalRevenue << "\n";
    cout << "====================================================================\n";
}

} // namespace

void displaySummarySortedByDeviceType(const TransactionManager& txManager) {
    vector<DeviceSummary> summaries = aggregateByDeviceType(txManager.getHead());
    if (!summaries.empty()) {
        mergeSortByDevice(summaries, 0, static_cast<int>(summaries.size()) - 1);
    }
    renderSummaryTable(summaries,
                       "SUMMARY REPORT (SORTED BY DEVICE TYPE)",
                       "Merge Sort");
}

void displaySummarySortedByTotalIncome(const TransactionManager& txManager) {
    vector<DeviceSummary> summaries = aggregateByDeviceType(txManager.getHead());
    if (!summaries.empty()) {
        quickSortByIncome(summaries, 0, static_cast<int>(summaries.size()) - 1);
    }
    renderSummaryTable(summaries,
                       "SUMMARY REPORT (SORTED BY TOTAL INCOME)",
                       "Quick Sort");
}

void summaryReportMenu(const TransactionManager& txManager) {
    int choice = 0;
    do {
        cout << "\n--- Summary Report Menu ---\n";
        cout << "1. Summary Report Sorted by Device Types\n";
        cout << "2. Summary Report Sorted by Total Incomes\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[!] Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                displaySummarySortedByDeviceType(txManager);
                break;
            case 2:
                displaySummarySortedByTotalIncome(txManager);
                break;
            case 3:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "[!] Please select 1, 2, or 3.\n";
                break;
        }
    } while (choice != 3);
}
