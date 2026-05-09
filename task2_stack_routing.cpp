/*
 * ============================================================
 *  Swift-Load Logistics – Task 2
 *  Unit 19: Data Structures & Algorithms
 * ============================================================
 *  Covers:
 *    P2  – Memory stack & function call simulation
 *    P3  – Formal Stack ADT (LIFO) implementation
 *    P6  – Big O asymptotic analysis demonstration
 *    P7  – Measuring efficiency (time & memory)
 *    M5  – Trade-off illustration (array vs tree lookup)
 *    D1  – Dijkstra's shortest path (routing analysis)
 * ============================================================
 *  Compile: g++ -std=c++11 -o task2 task2_stack_routing.cpp
 *  Run:     ./task2
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <chrono>
#include <climits>
#include <iomanip>
using namespace std;

// ============================================================
//  LIFO CALL STACK  (P2, P3)
// ============================================================
/*
 * Formal Stack ADT — imperative definition (P3):
 *
 *   Data:    S = sequence of strings; maxN = integer
 *   Invariant: 0 <= |S| <= maxN
 *
 *   push(item)  pre: NOT isFull()   post: S := S ++ [item]
 *   pop()       pre: NOT isEmpty()  post: removes & returns top
 *   peek()      pre: NOT isEmpty()  post: returns top, S unchanged
 *   isEmpty()   post: returns (|S| = 0)
 *   isFull()    post: returns (|S| = maxN)
 *   size()      post: returns |S|
 *
 *   All operations: O(1) time
 */
class CallStack {
private:
    vector<string> frames;
    int maxSize;

public:
    CallStack(int max = 100) : maxSize(max) {}

    void push(const string& funcName) {
        if (isFull()) {
            cout << "  [Stack] OVERFLOW — cannot push '"
                 << funcName << "'. Max depth reached.\n";
            return;
        }
        frames.push_back(funcName);
        cout << "  [Stack] PUSH → " << funcName
             << "  (depth: " << frames.size() << ")\n";
    }

    string pop() {
        if (isEmpty()) {
            cout << "  [Stack] UNDERFLOW — nothing to pop!\n";
            return "";
        }
        string top = frames.back();
        frames.pop_back();
        cout << "  [Stack] POP  ← " << top
             << "  (depth: " << frames.size() << ")\n";
        return top;
    }

    string peek() const {
        if (isEmpty()) return "(empty)";
        return frames.back();
    }

    bool isEmpty() const { return frames.empty(); }
    bool isFull()  const { return (int)frames.size() >= maxSize; }
    int  size()    const { return (int)frames.size(); }

    void display() const {
        cout << "  Stack state (top → bottom): ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (int i = (int)frames.size()-1; i >= 0; i--) {
            cout << "[" << frames[i] << "]";
            if (i > 0) cout << " → ";
        }
        cout << "\n";
    }
};

// ============================================================
//  DIJKSTRA'S SHORTEST PATH  (D1)
// ============================================================
/*
 * Models the Swift-Load distribution network as a weighted
 * directed graph. Nodes = locations, edges = road segments
 * with weights = travel time in minutes.
 *
 * Node map:
 *   0 = Warehouse (W)      4 = Binh Thanh (D)
 *   1 = District 3 (A)    5 = Go Vap (E)
 *   2 = District 7 (B)    6 = District 9 / Target (F)
 *   3 = Thu Duc (C)
 */
const int INF = INT_MAX;
const int NUM_NODES = 7;
const string NODE_NAMES[] = {
    "Warehouse(W)", "District3(A)", "District7(B)",
    "ThuDuc(C)", "BinhThanh(D)", "GoVap(E)", "District9(F)"
};

// Returns shortest distances from src to all nodes
vector<int> dijkstra(
    const vector<vector<pair<int,int>>>& graph, int src)
{
    vector<int> dist(NUM_NODES, INF);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;
    dist[src] = 0;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i].first;
            int w = graph[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    return dist;
}

// Reconstruct path from src to dst
vector<int> getPath(
    const vector<vector<pair<int,int>>>& graph,
    int src, int dst)
{
    vector<int> prev(NUM_NODES, -1);
    vector<int> dist(NUM_NODES, INF);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;
    dist[src] = 0;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i].first;
            int w = graph[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v])
        path.insert(path.begin(), v);
    return path;
}

// ============================================================
//  BIG O DEMO  (P6)
// ============================================================
void bigODemo() {
    cout << "--- Big O Growth Comparison (P6) ---\n";
    cout << "  n        O(1)  O(log n)  O(n)    O(n log n)  O(n²)\n";
    cout << "  -------------------------------------------------------\n";

    vector<int> sizes = {10, 100, 1000, 10000, 100000};
    for (int n : sizes) {
        int logN  = 0; int tmp = n; while (tmp > 1) { tmp /= 2; logN++; }
        long nlogn = (long)n * logN;
        long n2    = (long)n * n;
        cout << "  " << setw(6) << n
             << "  " << setw(4) << 1
             << "  " << setw(8) << logN
             << "  " << setw(6) << n
             << "  " << setw(10) << nlogn
             << "  " << setw(9) << (n2 > 999999999 ? 999999999 : n2)
             << (n2 > 999999999 ? "+" : " ") << "\n";
    }
    cout << "\n";
}

// ============================================================
//  EFFICIENCY MEASUREMENT  (P7)
// ============================================================
// Linear search for comparison baseline
int linearSearch(const vector<float>& arr, float target) {
    for (int i = 0; i < (int)arr.size(); i++)
        if (arr[i] == target) return i;
    return -1;
}

// Binary search (simulates O(log n) lookup on sorted array)
int binarySearch(const vector<float>& arr, float target) {
    int lo = 0, hi = (int)arr.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) hi = mid - 1; // descending
        else lo = mid + 1;
    }
    return -1;
}

// ============================================================
//  MAIN — TASK 2 DEMO
// ============================================================
int main() {
    cout << "============================================\n";
    cout << "  Task 2: Stack, Routing & Efficiency\n";
    cout << "============================================\n\n";

    // ── P2 / P3: Call Stack ───────────────────────────────
    cout << "--- Memory Stack: Function Call Simulation (P2, P3) ---\n";
    CallStack cs;
    cs.push("main()");
    cs.push("loadTruck()");
    cs.push("validateWeight()");
    cs.push("logEntry()");
    cout << "\n"; cs.display(); cout << "\n";

    // Functions return — stack unwinds
    cs.pop();   // logEntry returns
    cs.pop();   // validateWeight returns
    cs.pop();   // loadTruck returns
    cs.display();

    // Test underflow error handling
    cs.pop(); cs.pop();   // pop main + test empty
    cout << "\n";

    // ── D1: Dijkstra's Routing ────────────────────────────
    cout << "--- Dijkstra's Routing Algorithm (D1) ---\n";
    cout << "  Building Swift-Load distribution graph...\n\n";

    // Adjacency list: graph[u] = {(v, weight), ...}
    vector<vector<pair<int,int>>> graph(NUM_NODES);
    // W→A=8, W→B=12, A→C=6, A→D=10, B→D=5, B→E=9, C→F=7, D→F=4, E→F=11
    graph[0].push_back(make_pair(1, 8));
    graph[0].push_back(make_pair(2, 12));
    graph[1].push_back(make_pair(3, 6));
    graph[1].push_back(make_pair(4, 10));
    graph[2].push_back(make_pair(4, 5));
    graph[2].push_back(make_pair(5, 9));
    graph[3].push_back(make_pair(6, 7));
    graph[4].push_back(make_pair(6, 4));
    graph[5].push_back(make_pair(6, 11));

    int source = 0;  // Warehouse
    int target = 6;  // District 9 (F)

    vector<int> dist = dijkstra(graph, source);
    vector<int> path = getPath(graph, source, target);

    cout << "  Shortest distances from " << NODE_NAMES[source] << ":\n";
    for (int i = 0; i < NUM_NODES; i++) {
        cout << "    → " << setw(15) << NODE_NAMES[i] << " : ";
        if (dist[i] == INF) cout << "unreachable\n";
        else cout << dist[i] << " min\n";
    }

    cout << "\n  Optimal route to " << NODE_NAMES[target] << ":\n  ";
    for (int i = 0; i < (int)path.size(); i++) {
        cout << NODE_NAMES[path[i]];
        if (i + 1 < (int)path.size()) cout << " → ";
    }
    cout << "  (" << dist[target] << " min total)\n\n";

    // ── P6: Big O ─────────────────────────────────────────
    bigODemo();

    // ── P7: Efficiency Measurement ────────────────────────
    cout << "--- Efficiency Measurement (P7) ---\n";
    vector<float> sorted = {90,89,78,67,56,45,42,34,30,23,12,11};

    // Time linear search
    auto t1 = chrono::high_resolution_clock::now();
    int idx1 = linearSearch(sorted, 34.0f);
    auto t2 = chrono::high_resolution_clock::now();
    cout << "  Linear Search (O(n)):  index=" << idx1
         << "  time=" << chrono::duration_cast<chrono::nanoseconds>(t2-t1).count()
         << " ns\n";

    // Time binary search
    t1 = chrono::high_resolution_clock::now();
    int idx2 = binarySearch(sorted, 34.0f);
    t2 = chrono::high_resolution_clock::now();
    cout << "  Binary Search (O(log n)): index=" << idx2
         << "  time=" << chrono::duration_cast<chrono::nanoseconds>(t2-t1).count()
         << " ns\n\n";

    // ── M5: Trade-off ─────────────────────────────────────
    cout << "--- Trade-off: Array vs Tree for Inventory (M5) ---\n";
    cout << "  For 12 items:\n";
    cout << "    Sorted Array insert: O(n) = up to 12 shifts\n";
    cout << "    AVL Tree insert:     O(log n) = ~4 comparisons\n";
    cout << "  For 10,000 items:\n";
    cout << "    Sorted Array insert: O(n) = up to 10,000 shifts\n";
    cout << "    AVL Tree insert:     O(log n) = ~14 comparisons\n";
    cout << "  Conclusion: AVL Tree wins on insert-heavy workloads.\n\n";

    cout << "============================================\n";
    cout << "  Task 2 complete.\n";
    cout << "============================================\n";
    return 0;
}
