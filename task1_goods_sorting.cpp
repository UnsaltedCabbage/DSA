/*
 * ============================================================
 *  Swift-Load Logistics – Task 1
 *  Unit 19: Data Structures & Algorithms
 * ============================================================
 *  Covers:
 *    P1  – Goods ADT (design specification)
 *    M1  – FIFO Queue for truck loading bay
 *    M2  – Bubble Sort vs QuickSort (descending)
 *    M3  – Encapsulation / information hiding
 *    D2  – Imperative ADT as basis for OOP
 * ============================================================
 *  Compile: g++ -std=c++11 -o task1 task1_goods_sorting.cpp
 *  Run:     ./task1
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
using namespace std;

// ============================================================
//  GOODS ADT  (P1, M3, D2)
// ============================================================
/*
 * The Goods class is an Abstract Data Type that models a
 * single cargo item. Private fields enforce encapsulation
 * (M3) — weight can never be set to an invalid value from
 * outside the class.
 *
 * Evolution note (D2): This class is the direct OOP
 * formalisation of the imperative Goods ADT specified in
 * the report. The private keyword enforces what the ADT
 * specification only recommended by convention.
 */
class Goods {
private:
    string name;
    string type;
    float  weight;  // kg — must always be > 0

public:
    // Constructor — enforces pre-condition: weight > 0
    Goods(string n, string t, float w) {
        name = n;
        type = t;
        if (w > 0) {
            weight = w;
        } else {
            cout << "[Warning] Invalid weight for '" << n
                 << "'. Defaulting to 0.\n";
            weight = 0;
        }
    }

    // Getters — read-only access (information hiding)
    string getName()   const { return name; }
    string getType()   const { return type; }
    float  getWeight() const { return weight; }

    // Setter with validation — rejects w <= 0
    void setWeight(float w) {
        if (w > 0) {
            weight = w;
        } else {
            cout << "[Error] Weight must be positive. "
                 << "Update rejected for '" << name << "'.\n";
        }
    }

    void display() const {
        cout << "  Name   : " << name   << "\n"
             << "  Type   : " << type   << "\n"
             << "  Weight : " << weight << " kg\n";
    }
};

// ============================================================
//  FIFO QUEUE  (M1)
// ============================================================
/*
 * Models the truck loading bay queue.
 * First truck to arrive is the first to be served.
 * Enqueue and Dequeue are both O(1).
 */
class TruckQueue {
private:
    vector<string> trucks;
    int front;

public:
    TruckQueue() : front(0) {}

    void enqueue(const string& truckId) {
        trucks.push_back(truckId);
        cout << "  [Enqueue] Truck '" << truckId
             << "' joined the bay queue.\n";
    }

    string dequeue() {
        if (isEmpty()) {
            cout << "  [Dequeue] No trucks waiting.\n";
            return "";
        }
        string t = trucks[front++];
        cout << "  [Dequeue] Truck '" << t
             << "' enters the loading bay.\n";
        return t;
    }

    bool isEmpty() const {
        return front >= (int)trucks.size();
    }

    int size() const {
        return (int)trucks.size() - front;
    }

    void display() const {
        cout << "  Queue (Front → Rear): ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (int i = front; i < (int)trucks.size(); i++) {
            cout << trucks[i];
            if (i + 1 < (int)trucks.size()) cout << " → ";
        }
        cout << "\n";
    }
};

// ============================================================
//  SORTING ALGORITHMS  (M2)
// ============================================================

// --- Bubble Sort Descending — O(n²) time, O(1) space ---
void bubbleSort(vector<float>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        // Early exit if already sorted
        if (!swapped) break;
    }
}

// --- QuickSort Descending — O(n log n) avg, O(log n) space ---
int partition(vector<float>& arr, int low, int high) {
    float pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] >= pivot) {   // >= for descending
            swap(arr[++i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<float>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low,    pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printWeights(const vector<float>& v, const string& label) {
    cout << "  " << label << ": ";
    for (float w : v) cout << w << " ";
    cout << "\n";
}

// ============================================================
//  MAIN — TASK 1 DEMO
// ============================================================
int main() {
    cout << "============================================\n";
    cout << "  Task 1: Goods ADT, Queue & Sorting\n";
    cout << "============================================\n\n";

    // ── P1 / M3 / D2: Goods ADT ──────────────────────────
    cout << "--- Goods ADT (P1, M3, D2) ---\n";
    Goods g1("Steel Rods",   "Bulk",     78.5f);
    Goods g2("Glass Panes",  "Fragile",  34.2f);
    Goods g3("Laptops",      "Fragile",  12.0f);

    g1.display();
    cout << "\n";

    // Demonstrate encapsulation — invalid updates rejected
    g1.setWeight(-50.0f);    // rejected
    g1.setWeight(80.0f);     // accepted
    cout << "  Updated weight: " << g1.getWeight() << " kg\n\n";

    // Demonstrate invalid construction
    Goods bad("Invalid Item", "Unknown", -5.0f);
    cout << "\n";

    // ── M1: FIFO Queue ────────────────────────────────────
    cout << "--- FIFO Queue: Truck Loading Bay (M1) ---\n";
    TruckQueue bay;
    bay.enqueue("Truck-A");
    bay.enqueue("Truck-B");
    bay.enqueue("Truck-C");
    bay.enqueue("Truck-D");
    bay.display();
    cout << "\n";
    bay.dequeue();
    bay.dequeue();
    bay.display();
    bay.dequeue();
    bay.dequeue();
    bay.dequeue();   // empty — error handled
    cout << "\n";

    // ── M2: Sorting ───────────────────────────────────────
    cout << "--- Sorting Comparison: Bubble vs QuickSort (M2) ---\n";
    vector<float> w1 = {45,12,78,34,90,23,56,67,11,89,42,30};
    vector<float> w2 = w1;

    printWeights(w1, "Original  ");

    auto t1 = chrono::high_resolution_clock::now();
    bubbleSort(w1);
    auto t2 = chrono::high_resolution_clock::now();
    printWeights(w1, "BubbleSort");
    cout << "  Time: "
         << chrono::duration_cast<chrono::microseconds>(t2-t1).count()
         << " µs  | Complexity: O(n²)\n\n";

    t1 = chrono::high_resolution_clock::now();
    quickSort(w2, 0, w2.size() - 1);
    t2 = chrono::high_resolution_clock::now();
    printWeights(w2, "QuickSort ");
    cout << "  Time: "
         << chrono::duration_cast<chrono::microseconds>(t2-t1).count()
         << " µs  | Complexity: O(n log n)\n\n";

    cout << "============================================\n";
    cout << "  Task 1 complete.\n";
    cout << "============================================\n";
    return 0;
}
