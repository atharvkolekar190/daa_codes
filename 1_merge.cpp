#include <bits/stdc++.h>
using namespace std;

struct Order {
    string order_id;
    time_t timestamp;
};

// Generate random orders using rand()
void generate_sample_orders(vector<Order> &orders, int n) {
    tm base_time{};
    base_time.tm_year = 2025 - 1900;
    base_time.tm_mon  = 5;  // June (0-based)
    base_time.tm_mday = 24;
    base_time.tm_hour = 12;
    time_t base = mktime(&base_time);
    orders.resize(n);
    for (int i = 0; i < n; i++) {
        int random_minutes = rand() % 100000; // up to ~70 days
        orders[i].timestamp = base + random_minutes * 60;
        orders[i].order_id  = "ORD" + to_string(i + 1);
    }
}
void merge(vector<Order> &orders, int left, int mid, int right) {
    int i = left, j = mid + 1;
    vector<Order> temp;
    while (i <= mid && j <= right) {
        if (orders[i].timestamp <= orders[j].timestamp) {
            temp.push_back(orders[i]);
            i++;
        } else {
            temp.push_back(orders[j]);
            j++;
        }
    }
    while (i <= mid)  temp.push_back(orders[i++]);
    while (j <= right) temp.push_back(orders[j++]);
    for (int k = left; k <= right; k++) {
        orders[k] = temp[k - left];
    }
}

void merge_sort(vector<Order> &orders, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort(orders, left, mid);
    merge_sort(orders, mid + 1, right);
    merge(orders, left, mid, right);
}

// Print first n orders
void print_first_n_orders(const vector<Order> &orders, int n) {
    for (int i = 0; i < n && i < (int)orders.size(); i++) {
        cout << orders[i].order_id << " - " << ctime(&orders[i].timestamp);
    }
}

int main() {
    srand(time(nullptr));
    vector<Order> orders;

    cout << "Generating orders..." << endl;
    generate_sample_orders(orders, 10000); // smaller number for testing

    cout << "Sorting orders..." << endl;
    merge_sort(orders, 0, (int)orders.size() - 1);

    cout << "\nFirst 20 sorted orders:\n";
    print_first_n_orders(orders, 20);
    return 0;
}
