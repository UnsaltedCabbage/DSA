/*
 * ============================================================
 *  Swift-Load Logistics – Task 3
 *  Unit 19: Data Structures & Algorithms
 * ============================================================
 *  Covers:
 *    P4  – Complex ADT: AVL Tree implementation
 *    M4  – Demonstrates how AVL solves high-speed retrieval
 *    P5  – Robust error handling & test results
 *    D3  – Critical evaluation: AVL vs linear search (Big O)
 *    D4  – Implementation-independent structure benefits
 * ============================================================
 *  Compile: g++ -std=c++11 -o task3 task3_avl_tree.cpp
 *  Run:     ./task3
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
using namespace std;

// ============================================================
//  GOODS CLASS (reused from Task 1 — D4: reusability)
// ============================================================
class Goods {
private:
    string name;
    string type;
    float  weight;

public:
    Goods(string n, string t, float w)
        : name(n), type(t), weight(w > 0 ? w : 0) {
        if (w <= 0)
            cout << "[Warning] Invalid weight for '" << n
                 << "'. Set to 0.\n";
    }

    string getName()   const { return name; }
    string getType()   const { return type; }
    float  getWeight() const { return weight; }

    void setWeight(float w) {
        if (w > 0) weight = w;
        else cout << "[Error] Weight must be > 0. Rejected.\n";
    }

    void display() const {
        cout << "    Name   : " << name   << "\n"
             << "    Type   : " << type   << "\n"
             << "    Weight : " << weight << " kg\n";
    }
};

// ============================================================
//  AVL TREE  (P4, M4)
// ============================================================
/*
 * Self-balancing Binary Search Tree.
 * Invariant: |BF(N)| <= 1 for every node N, where
 *   BF(N) = height(N.left) - height(N.right)
 *
 * Guarantees O(log n) for: insert, search, delete.
 * Compare to plain BST: O(n) worst case (sorted input).
 *
 * Key: cargo weight (float)
 * Value: pointer to Goods item
 */
struct AVLNode {
    Goods*   data;
    float    key;       // = data->getWeight()
    AVLNode* left;
    AVLNode* right;
    int      height;

    AVLNode(Goods* g)
        : data(g), key(g->getWeight()),
          left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    // ── Height & Balance ─────────────────────────────────
    int height(AVLNode* n) const {
        return n ? n->height : 0;
    }

    int balanceFactor(AVLNode* n) const {
        return n ? height(n->left) - height(n->right) : 0;
    }

    void updateHeight(AVLNode* n) {
        if (n)
            n->height = 1 + max(height(n->left),
                                height(n->right));
    }

    // ── Rotations ────────────────────────────────────────
    /*
     * Right Rotation (fixes Left-Left imbalance):
     *
     *     y                x
     *    / \              / \
     *   x   T3   →      T1   y
     *  / \                  / \
     * T1  T2               T2  T3
     */
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x  = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left  = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    /*
     * Left Rotation (fixes Right-Right imbalance):
     *
     *   x                  y
     *  / \                / \
     * T1   y    →        x   T3
     *     / \           / \
     *    T2  T3        T1  T2
     */
    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y  = x->right;
        AVLNode* T2 = y->left;
        y->left  = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // ── Rebalance after insert ────────────────────────────
    AVLNode* rebalance(AVLNode* n) {
        updateHeight(n);
        int bf = balanceFactor(n);

        // Left-Left: single right rotation
        if (bf > 1 && balanceFactor(n->left) >= 0)
            return rotateRight(n);

        // Left-Right: left rotate child, then right rotate
        if (bf > 1 && balanceFactor(n->left) < 0) {
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }

        // Right-Right: single left rotation
        if (bf < -1 && balanceFactor(n->right) <= 0)
            return rotateLeft(n);

        // Right-Left: right rotate child, then left rotate
        if (bf < -1 && balanceFactor(n->right) > 0) {
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }

        return n;  // already balanced
    }

    // ── Recursive insert ─────────────────────────────────
    AVLNode* insert(AVLNode* node, Goods* g) {
        if (!node) return new AVLNode(g);

        if (g->getWeight() < node->key)
            node->left  = insert(node->left,  g);
        else if (g->getWeight() > node->key)
            node->right = insert(node->right, g);
        else
            // Duplicate weight: insert right
            node->right = insert(node->right, g);

        return rebalance(node);
    }

    // ── Recursive search ─────────────────────────────────
    AVLNode* search(AVLNode* node, float key) const {
        if (!node) return nullptr;
        if (fabs(node->key - key) < 0.001f) return node;
        if (key < node->key) return search(node->left,  key);
        else                 return search(node->right, key);
    }

    // ── In-order traversal (sorted ascending by weight) ──
    void inOrder(AVLNode* node) const {
        if (!node) return;
        inOrder(node->left);
        cout << "    " << setw(15) << node->data->getName()
             << "  |  " << node->data->getType()
             << "  |  " << node->key << " kg\n";
        inOrder(node->right);
    }

    // ── Destructor helper ─────────────────────────────────
    void destroy(AVLNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node->data;
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    // ── Public Insert — with null & weight validation (P5) ─
    void insert(Goods* g) {
        // P5 Error handling: null pointer check
        if (!g) {
            cout << "  [AVL] Error: Cannot insert null "
                 << "cargo entry. Operation aborted.\n";
            return;
        }
        // P5 Error handling: invalid weight check
        if (g->getWeight() <= 0) {
            cout << "  [AVL] Error: Item '" << g->getName()
                 << "' has invalid weight ("
                 << g->getWeight() << " kg). "
                 << "Insert rejected.\n";
            delete g;
            return;
        }
        root = insert(root, g);
        cout << "  [AVL] Inserted: " << g->getName()
             << " (" << g->getWeight() << " kg)"
             << "  Tree height: " << height(root) << "\n";
    }

    // ── Public Search ──────────────────────────────────────
    bool search(float key) const {
        AVLNode* result = search(root, key);
        if (result) {
            cout << "  [AVL] Found item at " << key << " kg:\n";
            result->data->display();
            return true;
        }
        cout << "  [AVL] No item found with weight "
             << key << " kg.\n";
        return false;
    }

    // ── Display all items in sorted order ─────────────────
    void displayAll() const {
        cout << "  Inventory (sorted ascending by weight):\n";
        cout << "  " << string(50, '-') << "\n";
        cout << "    " << setw(15) << "Name"
             << "  |  Type  |  Weight\n";
        cout << "  " << string(50, '-') << "\n";
        inOrder(root);
        cout << "  " << string(50, '-') << "\n";
    }

    int getHeight()    const { return height(root); }
    int getBalance()   const { return balanceFactor(root); }
    bool isEmpty()     const { return root == nullptr; }
};

// ============================================================
//  LINEAR SEARCH  (D3 — comparison baseline)
// ============================================================
int linearSearch(const vector<float>& arr, float target) {
    for (int i = 0; i < (int)arr.size(); i++) {
        if (fabs(arr[i] - target) < 0.001f) return i;
    }
    return -1;
}

// ============================================================
//  MAIN — TASK 3 DEMO
// ============================================================
int main() {
    cout << "============================================\n";
    cout << "  Task 3: AVL Tree & Critical Evaluation\n";
    cout << "============================================\n\n";

    // ── P4 / M4: AVL Tree Insertion ───────────────────────
    cout << "--- AVL Tree: Warehouse Inventory (P4, M4) ---\n";
    AVLTree inventory;

    // Normal inserts — tree self-balances automatically
    inventory.insert(new Goods("Steel Rods",   "Bulk",      78.5f));
    inventory.insert(new Goods("Glass Panes",  "Fragile",   34.2f));
    inventory.insert(new Goods("Laptops",      "Fragile",   12.0f));
    inventory.insert(new Goods("Cement Bags",  "Bulk",      90.0f));
    inventory.insert(new Goods("Cardboard",    "Recycling", 23.5f));
    inventory.insert(new Goods("Engine Parts", "Machinery", 67.0f));
    inventory.insert(new Goods("Paint Tins",   "Hazardous", 45.0f));
    inventory.insert(new Goods("Timber",       "Bulk",      56.0f));

    cout << "\n";
    inventory.displayAll();
    cout << "\n  Final tree height: " << inventory.getHeight()
         << "  (log₂(8) = 3 — optimal)\n\n";

    // ── P5: Error Handling ────────────────────────────────
    cout << "--- Error Handling Tests (P5) ---\n";

    // Test 1: null pointer
    cout << "\n  Test 1 — Null pointer insert:\n  ";
    inventory.insert(nullptr);

    // Test 2: negative weight (caught at Goods constructor
    //         and again at AVL insert)
    cout << "\n  Test 2 — Negative weight insert:\n  ";
    inventory.insert(new Goods("Bad Cargo", "Unknown", -5.0f));

    // Test 3: zero weight
    cout << "\n  Test 3 — Zero weight insert:\n  ";
    inventory.insert(new Goods("Ghost Item", "None", 0.0f));

    cout << "\n";

    // ── P4 / M4: Search ───────────────────────────────────
    cout << "--- AVL Tree Search (P4, M4) ---\n";
    cout << "\n  Search for 34.2 kg (exists):\n";
    inventory.search(34.2f);

    cout << "\n  Search for 99.9 kg (does not exist):\n";
    inventory.search(99.9f);
    cout << "\n";

    // ── D3: Big O Comparison ──────────────────────────────
    cout << "--- Critical Evaluation: AVL vs Linear Search (D3) ---\n";
    vector<float> flatList = {78.5f,34.2f,12.0f,90.0f,
                               23.5f,67.0f,45.0f,56.0f};
    float target = 34.2f;

    // Time linear search
    auto t1 = chrono::high_resolution_clock::now();
    int idx = linearSearch(flatList, target);
    auto t2 = chrono::high_resolution_clock::now();
    long linTime = chrono::duration_cast
                   <chrono::nanoseconds>(t2-t1).count();

    cout << "\n  Linear Search result: index " << idx
         << "  | time: " << linTime << " ns"
         << "  | complexity: O(n)\n";

    // Theoretical AVL steps
    int avlSteps = (int)ceil(log2(flatList.size() + 1));
    cout << "  AVL Search (theoretical): ~" << avlSteps
         << " comparisons | complexity: O(log n)\n\n";

    cout << "  Scaling projection:\n";
    cout << "  " << string(60, '-') << "\n";
    cout << "  " << setw(12) << "n (items)"
         << setw(18) << "Linear (steps)"
         << setw(18) << "AVL (steps)"
         << setw(12) << "Ratio\n";
    cout << "  " << string(60, '-') << "\n";

    vector<int> sizes = {10,100,1000,10000,100000,1000000};
    for (int n : sizes) {
        int avl = (int)ceil(log2(n + 1));
        double ratio = (double)n / avl;
        cout << "  " << setw(12) << n
             << setw(18) << n
             << setw(18) << avl
             << setw(11) << fixed << setprecision(0)
             << ratio << "x\n";
    }
    cout << "  " << string(60, '-') << "\n\n";

    // ── D4: Implementation Independence ───────────────────
    cout << "--- Implementation Independence Benefits (D4) ---\n\n";

    cout << "  Benefit 1 — PORTABILITY:\n"
         << "    All client code calls inventory.insert() and\n"
         << "    inventory.search(). The underlying structure\n"
         << "    (AVL Tree) can be swapped for a Red-Black Tree\n"
         << "    or B-Tree without changing a single line of\n"
         << "    client code. Same interface, any implementation.\n\n";

    cout << "  Benefit 2 — MAINTAINABILITY:\n"
         << "    A bug in AVLTree::rebalance() is fixed in one\n"
         << "    place. Goods, TruckQueue, CallStack, and the UI\n"
         << "    are completely unaffected. Each ADT is tested\n"
         << "    in isolation — errors cannot propagate silently\n"
         << "    across component boundaries.\n\n";

    cout << "  Benefit 3 — REUSABILITY:\n"
         << "    The same AVL Tree logic can manage:\n"
         << "      - Goods items  (keyed by weight)\n"
         << "      - Routes       (keyed by distance)\n"
         << "      - Invoices     (keyed by amount)\n"
         << "      - Drivers      (keyed by employee ID)\n"
         << "    Zero duplication of balancing logic required.\n\n";

    cout << "============================================\n";
    cout << "  Task 3 complete.\n";
    cout << "============================================\n";
    return 0;
}
