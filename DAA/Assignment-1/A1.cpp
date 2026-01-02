#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Knapsack {
    vector<int> profits;
    vector<int> weights;
    int capacity;
    int n;
};

int partition(vector<double>& arr, vector<int>& p, vector<int>& w, int low, int high) {
    double pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] > pivot) {
            i++;
            swap(arr[i], arr[j]);
            swap(p[i], p[j]);
            swap(w[i], w[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    swap(p[i + 1], p[high]);
    swap(w[i + 1], w[high]);
    return i + 1;
}

void quicksort(vector<double>& arr, vector<int>& p, vector<int>& w, int low, int high) {
    if (low < high) {
        int pi = partition(arr, p, w, low, high);
        quicksort(arr, p, w, low, pi - 1);
        quicksort(arr, p, w, pi + 1, high);
    }
}

double usingProfits(Knapsack& kp) {
    vector<int> profits = kp.profits;
    vector<int> weights = kp.weights;
    vector<double> sortKey(profits.begin(), profits.end());
    quicksort(sortKey, profits, weights, 0, kp.n - 1);

    double totalProfit = 0;
    int remW = kp.capacity;
    for (int i = 0; i < kp.n; i++) {
        if (remW >= weights[i]) {
            remW -= weights[i];
            totalProfit += profits[i];
        } else {
            totalProfit += profits[i] * ((double)remW / weights[i]);
            break;
        }
    }
    return totalProfit;
}

double usingWeights(Knapsack& kp) {
    vector<int> profits = kp.profits;
    vector<int> weights = kp.weights;
    vector<double> sortKey(weights.begin(), weights.end());
    quicksort(sortKey, profits, weights, 0, kp.n - 1);

    double totalProfit = 0;
    int remW = kp.capacity;
    for (int i = kp.n - 1; i >= 0; i--) {
        if (remW >= weights[i]) {
            remW -= weights[i];
            totalProfit += profits[i];
        } else {
            totalProfit += profits[i] * ((double)remW / weights[i]);
            break;
        }
    }
    return totalProfit;
}

double usingRatio(Knapsack& kp) {
    vector<int> profits = kp.profits;
    vector<int> weights = kp.weights;
    vector<double> ratio(kp.n);

    for (int i = 0; i < kp.n; i++)
        ratio[i] = (double)profits[i] / weights[i];

    quicksort(ratio, profits, weights, 0, kp.n - 1);

    double totalProfit = 0;
    int remW = kp.capacity;
    for (int i = 0; i < kp.n; i++) {
        if (remW >= weights[i]) {
            remW -= weights[i];
            totalProfit += profits[i];
        } else {
            totalProfit += profits[i] * ((double)remW / weights[i]);
            break;
        }
    }
    return totalProfit;
}

int main() {v 
    Knapsack kp;
    
    cout << "Enter number of items: ";
    cin >> kp.n;

    cout << "Enter knapsack capacity: ";
    cin >> kp.capacity;

    int p, w;
    cout << "Enter profit and weight for each item:\n";
    for (int i = 0; i < kp.n; i++) {
        cout << "Item " << i + 1 << ": ";
        cin >> p >> w;
        kp.profits.push_back(p);
        kp.weights.push_back(w);
    }

    cout << "\n----------------------------------------\n";
    cout << "  Fractional Knapsack Results\n";
    cout << "----------------------------------------\n";

    cout << "Profit by Profit Method       : " << usingProfits(kp) << endl;
    cout << "Profit by Weight Method       : " << usingWeights(kp) << endl;
    cout << "Profit by Ratio Method        : " << usingRatio(kp) << endl;

    cout << "----------------------------------------\n";

    return 0;
}

