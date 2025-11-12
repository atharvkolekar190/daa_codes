#include <bits/stdc++.h>
using namespace std;
struct Item {
    string name;
    double weight;
    double value;
    bool divisible;
    int priority;
    Item(string n, double w, double v, bool d, int p)
        : name(move(n)), weight(w), value(v), divisible(d), priority(p) {}
    double valuePerWeight() const { return value / weight; }
};
// Sort by priority (asc), then by value/weight (desc)
bool compare(const Item& a, const Item& b) {
    if (a.priority != b.priority) return a.priority < b.priority;
    return a.valuePerWeight() > b.valuePerWeight();
}

double fractionalKnapsack(vector<Item> items, double capacity, double& totalWeightCarried) {
    sort(items.begin(), items.end(), compare);
    double totalValue = 0.0;
    totalWeightCarried = 0.0;
    for (const auto& item : items) {
        if (capacity <= 0.0) break;
        if (item.divisible) {
            double take = min(item.weight, capacity);
            totalValue += item.valuePerWeight() * take;
            totalWeightCarried += take;
            capacity -= take;
        } else if (item.weight <= capacity) {
            totalValue += item.value;
            totalWeightCarried += item.weight;
            capacity -= item.weight;
        }
    }
    return totalValue;
}

int main() {
    int n;
    cout << "Enter number of items: ";
    cin >> n;
    vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; ++i) {
        string name;
        double weight, value;
        int divisibleInt, priority;
        cout << "\nItem #" << (i + 1) << " details:\n";
        cout << "Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Weight (kg): ";
        cin >> weight;
        cout << "Utility value: ";
        cin >> value;
        cout << "Is it divisible? (1 = Yes, 0 = No): ";
        cin >> divisibleInt;
        cout << "Priority (1 = High, 2 = Medium, 3 = Low): ";
        cin >> priority;
        items.emplace_back(name, weight, value, divisibleInt == 1, priority);
    }
    double capacity;
    cout << "\nEnter total capacity (kg): ";
    cin >> capacity;
    double totalWeightCarried = 0.0;
    double maxValue = fractionalKnapsack(items, capacity, totalWeightCarried);
    cout << fixed << setprecision(2);
    cout << "\n===== Result =====\n";
    cout << "Total weight carried: " << totalWeightCarried << " kg\n";
    cout << "Total utility value: " << maxValue << " units\n";
    return 0;
}