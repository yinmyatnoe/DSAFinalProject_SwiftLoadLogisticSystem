#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <chrono>
#include <stdexcept>
#include <algorithm>
#include <list>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <tuple>

using namespace std;
using namespace std::chrono;

// ============================================
// Helper: Robust integer input
// ============================================

int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Invalid input. Please enter a number.\n";
        } else {
            cin.ignore(1000, '\n');  // consume trailing newline
            return value;
        }
    }
}

// ============================================
// Task 1.1 — Goods Data Structure
// ============================================

struct Goods {
    string name;    // Name/description of the cargo
    string type;    // Category: Electronics, Food, Machinery, etc.
    double weight;  // Weight in kilograms
};

void displayGoods(const Goods& g) {
    cout << "=== Cargo Information ===" << endl;
    cout << "Name: " << g.name << endl;
    cout << "Type: " << g.type << endl;
    cout << "Weight: " << g.weight << " kg" << endl;
    cout << "==========================================" << endl;
}

void demonstrateGoodsStruct() {
    cout << "\n--- 1.1 Goods Data Structure ---\n";

    Goods g1 = {"Laptop", "Electronics", 2.5};
    cout << "Original weight: " << g1.weight << " kg" << endl;

    g1.weight = 3.0;
    cout << "Updated weight: " << g1.weight << " kg" << endl;

    g1.type = "Electronics - Fragile";

    displayGoods(g1);
}

// ============================================
// Task 1.2 — FIFO Queue (Loading Bay)
// ============================================

struct Truck {
    string id;
    string destination;
    int cargoCount;
};

void demonstrateFIFOQueue() {
    cout << "\n--- 1.2 FIFO Queue (Loading Bay) ---\n";

    queue<Truck> loadingBay;

    cout << "\n*** TRUCKS ARRIVING AT LOADING BAY ***\n" << endl;

    Truck truck1 = {"T-X01", "District 2", 0};
    loadingBay.push(truck1);
    cout << "Truck T-X01 arrives and joins the queue." << endl;
    cout << "Queue size: " << loadingBay.size() << endl;

    Truck truck2 = {"T-Y02", "Binh Duong", 0};
    loadingBay.push(truck2);
    cout << "\nTruck T-Y02 arrives and joins the queue." << endl;
    cout << "Queue size: " << loadingBay.size() << endl;

    Truck truck3 = {"T-Z03", "Long An", 0};
    loadingBay.push(truck3);
    cout << "\nTruck T-Z03 arrives and joins the queue." << endl;
    cout << "Queue size: " << loadingBay.size() << endl;

    cout << "\n\n*** LOADING BAY OPERATOR BEGINS LOADING ***\n" << endl;

    while (!loadingBay.empty()) {
        Truck currentTruck = loadingBay.front();
        cout << "Loading: " << currentTruck.id
             << " -> Destination: " << currentTruck.destination << endl;
        loadingBay.pop();
        cout << "Truck " << currentTruck.id << " has departed." << endl;
        cout << "Remaining trucks in queue: " << loadingBay.size() << "\n" << endl;
    }

    cout << "Loading bay is now empty. All trucks processed." << endl;
}

// ============================================
// Task 1.3 — Sorting (Static Demo)
// ============================================

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] > pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "\n";
}

void demonstrateSorting() {
    cout << "\n--- 1.3 Sorting 12 Cargo Weights ---\n";

    int weights1[] = {85, 38, 195, 65, 220, 140, 55, 125, 170, 40, 110, 155};
    int weights2[] = {85, 38, 195, 65, 220, 140, 55, 125, 170, 40, 110, 155};
    int n = 12;

    cout << "Initial Array: ";
    printArray(weights1, n);

    auto start = high_resolution_clock::now();
    bubbleSort(weights1, n);
    auto stop = high_resolution_clock::now();
    auto bubbleDuration = duration_cast<microseconds>(stop - start).count();

    cout << "Bubble Sort result: ";
    printArray(weights1, n);
    cout << "Bubble Sort time: " << bubbleDuration << " microseconds\n";

    start = high_resolution_clock::now();
    quickSort(weights2, 0, n - 1);
    stop = high_resolution_clock::now();
    auto quickDuration = duration_cast<microseconds>(stop - start).count();

    cout << "QuickSort result:  ";
    printArray(weights2, n);
    cout << "QuickSort time:    " << quickDuration << " microseconds\n";

    cout << "\nComplexity comparison:\n";
    cout << "  Bubble Sort: O(n^2)     -> " << n * n << " max comparisons\n";
    cout << "  QuickSort:   O(n log n) -> ~" << (int)(n * log2(n)) << " comparisons\n";
}

// ============================================
// Task 1.4 — Encapsulation with Error Handling
// ============================================

class GoodsSecure {
private:
    string name;
    string type;
    double weight;

public:
    GoodsSecure() : name(""), type(""), weight(0.0) {}

    GoodsSecure(string n, string t, double w) {
        if (n.empty()) {
            throw invalid_argument("Error: Item name cannot be empty!");
        }
        if (t.empty()) {
            throw invalid_argument("Error: Item type cannot be empty!");
        }
        name = n;
        type = t;
        setWeight(w);
    }

    void setWeight(double w) {
        if (w > 0) {
            weight = w;
        } else {
            throw invalid_argument("Error: Weight must be positive! Value '" + to_string(w) + "' rejected.");
        }
    }

    void setType(string t) {
        type = t;
    }

    double getWeight() const { return weight; }
    string getName() const { return name; }
    string getType() const { return type; }

    void display() const {
        cout << "  Item: " << name << " | Type: " << type << " | Weight: " << weight << "kg\n";
    }
};

void demonstrateEncapsulation() {
    cout << "\n--- 1.4 Encapsulation (Information Hiding) ---\n";

    try {
        GoodsSecure g1("MacBook Pro", "Electronics", 2.5);
        g1.display();

        cout << "\nAttempting to set negative weight (-50):\n";
        g1.setWeight(-50);

        cout << "\nAttempting to set valid weight (3.5):\n";
        g1.setWeight(3.5);
        g1.display();

        cout << "\nAttempting to set type:\n";
        g1.setType("Electronics - Fragile");
        g1.display();

    } catch (const exception& e) {
        cout << "\n  Exception caught: " << e.what() << endl;
    }

    cout << "\nBenefits of encapsulation:\n";
    cout << "  - Prevents invalid weight values\n";
    cout << "  - Protects cargo data\n";
    cout << "  - Easier maintenance\n";
}

// ============================================
// Task 2.1 — Memory Stack & Function Calls (Static Demo)
// ============================================

double calculateWeight(double items[], int count) {
    double total = 0;
    for (int i = 0; i < count; i++) {
        total += items[i];
    }
    return total;
}

void loadTruck(double items[], int count) {
    double total = calculateWeight(items, count);
    cout << "  Total cargo weight: " << total << "kg\n";
}

void demonstrateCallStack() {
    cout << "\n--- 2.1 Memory Stack & Function Calls ---\n";

    double cargo[] = {95, 42, 115, 78, 210, 150};

    cout << "Call order: main() -> loadTruck() -> calculateWeight()\n";
    cout << "Function call stack visualization:\n";
    cout << "  [Top] calculateWeight()\n";
    cout << "  [Middle] loadTruck()\n";
    cout << "  [Bottom] main()\n";

    loadTruck(cargo, 6);

    cout << "\nStack unwinds: calculateWeight() returns -> loadTruck() returns\n";
}

// ============================================
// Task 2.2 — Formal Stack ADT (LIFO)
// ============================================

template <typename T>
class Stack {
private:
    vector<T> data;

public:
    void push(T item) {
        data.push_back(item);
    }

    void pop() {
        if (isEmpty()) {
            throw runtime_error("Stack underflow: cannot pop from empty stack");
        }
        data.pop_back();
    }

    T top() const {
        if (isEmpty()) {
            throw runtime_error("Stack underflow: cannot read top of empty stack");
        }
        return data.back();
    }

    bool isEmpty() const {
        return data.empty();
    }

    int size() const {
        return (int)data.size();
    }

    void clear() {
        data.clear();
    }
};

void demonstrateStackADT() {
    cout << "\n--- 2.2 Stack ADT (LIFO Loading) ---\n";

    Stack<string> cargoStack;

    cargoStack.push("Container X - Electronics");
    cargoStack.push("Container Y - Food");
    cargoStack.push("Container Z - Machinery");

    cout << "Cargo loaded. Items on truck: " << cargoStack.size() << endl;
    cout << "Next to unload (top): " << cargoStack.top() << endl;

    cout << "\nUnloading at destination (LIFO):\n";
    int order = 1;
    while (!cargoStack.isEmpty()) {
        cout << "  " << order++ << ". Unloaded: " << cargoStack.top() << endl;
        cargoStack.pop();
    }

    cout << "\nNote: Last item loaded is unloaded first!" << endl;
}

// ============================================
// Task 2.3 — Asymptotic Analysis (Big O) (Static Demo)
// ============================================

int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) return i;
    }
    return -1;
}

int binarySearch(int arr[], int n, int target) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] > target) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

void demonstrateBigO() {
    cout << "\n--- 2.3 Asymptotic Analysis (Big O) ---\n";

    int sorted[] = {42, 45, 60, 78, 95, 100, 115, 135, 150, 160, 185, 210};
    int n = 12;
    int target = 160;

    cout << "Searching for " << target << " in sorted cargo list:\n";

    auto start = high_resolution_clock::now();
    int linResult = linearSearch(sorted, n, target);
    auto linTime = duration_cast<nanoseconds>(high_resolution_clock::now() - start).count();
    cout << "  Linear Search O(n):     found at index " << linResult << " | " << linTime << " ns\n";

    start = high_resolution_clock::now();
    int binResult = binarySearch(sorted, n, target);
    auto binTime = duration_cast<nanoseconds>(high_resolution_clock::now() - start).count();
    cout << "  Binary Search O(log n): found at index " << binResult << " | " << binTime << " ns\n";

    cout << "\nFor n=10,000 items:\n";
    cout << "  O(n)     = up to 10,000 steps\n";
    cout << "  O(log n) = up to ~14 steps\n";
}

// ============================================
// Task 2.4 — Two Ways to Measure Efficiency (Static Demo)
// ============================================

int partition(vector<double>& arr, int low, int high) {
    double pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] >= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<double>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void demonstrateTimeEfficiency() {
    cout << "\n--- Time Efficiency Measurement ---\n";

    vector<double> weights(10000);
    for (int i = 0; i < 10000; i++) {
        weights[i] = rand() % 1000;
    }

    cout << "Dataset: 10,000 random weights (0-999 kg)\n";

    auto start = high_resolution_clock::now();
    quickSort(weights, 0, weights.size() - 1);
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<milliseconds>(end - start);
    cout << "Time to sort 10,000 items: " << duration.count() << " ms\n";

    cout << "\nTime complexity measures execution speed.\n";
}

void demonstrateMemoryEfficiency() {
    cout << "\n--- Space Efficiency Measurement ---\n";

    cout << "MEASURE 1: Size of a single object\n";
    cout << "  Size of one Goods object: " << sizeof(GoodsSecure) << " bytes\n";
    cout << "  Size of string object:    " << sizeof(string) << " bytes\n";

    cout << "\nMEASURE 2: Memory for 10,000 items\n";
    int itemCount = 10000;
    vector<GoodsSecure> inventory;
    inventory.reserve(itemCount);

    for (int i = 0; i < itemCount; i++) {
        inventory.push_back(GoodsSecure("Item_" + to_string(i), "General", 10.0));
    }

    size_t memoryUsed = sizeof(GoodsSecure) * itemCount;
    cout << "  Memory for " << itemCount << " items: " << memoryUsed / 1024 << " KB\n";

    cout << "\nMEASURE 3: Vector overhead\n";
    cout << "  Vector overhead: " << sizeof(inventory) << " bytes\n";

    cout << "\nMEASURE 4: Memory for 100,000 items\n";
    itemCount = 100000;
    inventory.reserve(itemCount);
    for (int i = 0; i < itemCount; i++) {
        inventory.push_back(GoodsSecure("Item_" + to_string(i), "General", 10.0));
    }
    memoryUsed = sizeof(GoodsSecure) * itemCount;
    cout << "  Memory for " << itemCount << " items: "
         << memoryUsed / (1024 * 1024) << " MB\n";

    cout << "\nSpace complexity measures memory consumption.\n";
}

void demonstrateEfficiencyMeasurement() {
    cout << "\n--- 2.4 Two Ways to Measure Algorithm Efficiency ---\n";

    demonstrateTimeEfficiency();

    cout << "\n---\n";

    demonstrateMemoryEfficiency();
}

// ============================================
// Task 2.5 — List ADT Trade-off (Static Demo)
// ============================================

void demonstrateListTradeoff() {
    cout << "\n--- 2.5 List ADT Trade-off ---\n";
    cout << "=== List ADT Implementation Trade-off ===\n\n";

    cout << "--- ARRAY IMPLEMENTATION ---\n";
    vector<int> arr = {10, 20, 30, 40, 50};

    cout << "Original array: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    cout << "Access element at index 2: " << arr[2] << "  [O(1) - instant]\n";

    arr.insert(arr.begin() + 2, 25);
    cout << "After inserting 25 at index 2: ";
    for (int x : arr) cout << x << " ";
    cout << "  [O(n) - shifted elements]\n\n";

    cout << "--- LINKED LIST IMPLEMENTATION ---\n";
    list<int> linked = {10, 20, 30, 40, 50};

    cout << "Original linked list: ";
    for (int x : linked) cout << x << " ";
    cout << endl;

    auto it = linked.begin();
    advance(it, 2);
    cout << "Access element at index 2: " << *it << "  [O(n) - traversed from head]\n";

    auto pos = linked.begin();
    advance(pos, 2);
    linked.insert(pos, 25);
    cout << "After inserting 25 at index 2: ";
    for (int x : linked) cout << x << " ";
    cout << "  [O(1) - updated pointers]\n";

    cout << "\nTrade-off Summary:\n";
    cout << "  Array:   Fast access (O(1)), slow insertion in middle (O(n))\n";
    cout << "  Linked List: Slow access (O(n)), fast insertion in middle (O(1))\n";
}

// ============================================
// TASK 3.1 — AVL Tree Implementation
// ============================================

template<typename K, typename V>
struct AVLNode {
    K key;
    V value;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const K& k, const V& v)
        : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
};

template<typename K, typename V>
class AVLTree {
private:
    AVLNode<K, V>* root;

    int getHeight(AVLNode<K, V>* node) {
        return node ? node->height : 0;
    }

    int getBalance(AVLNode<K, V>* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    AVLNode<K, V>* rightRotate(AVLNode<K, V>* y) {
        AVLNode<K, V>* x = y->left;
        AVLNode<K, V>* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    AVLNode<K, V>* leftRotate(AVLNode<K, V>* x) {
        AVLNode<K, V>* y = x->right;
        AVLNode<K, V>* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    AVLNode<K, V>* insert(AVLNode<K, V>* node, const K& key, const V& value) {
        if (!node) {
            return new AVLNode<K, V>(key, value);
        }

        if (key < node->key) {
            node->left = insert(node->left, key, value);
        } else if (key > node->key) {
            node->right = insert(node->right, key, value);
        } else {
            throw runtime_error("Error: Duplicate key! Item '" + key + "' already exists.");
        }

        node->height = max(getHeight(node->left), getHeight(node->right)) + 1;

        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key) {
            return rightRotate(node);
        }

        if (balance < -1 && key > node->right->key) {
            return leftRotate(node);
        }

        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    AVLNode<K, V>* minValueNode(AVLNode<K, V>* node) {
        AVLNode<K, V>* current = node;
        while (current && current->left) {
            current = current->left;
        }
        return current;
    }

    AVLNode<K, V>* deleteNode(AVLNode<K, V>* node, const K& key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            if (!node->left || !node->right) {
                AVLNode<K, V>* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            } else {
                AVLNode<K, V>* temp = minValueNode(node->right);
                node->key = temp->key;
                node->value = temp->value;
                node->right = deleteNode(node->right, temp->key);
            }
        }

        if (!node) return nullptr;

        node->height = max(getHeight(node->left), getHeight(node->right)) + 1;

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    V* search(AVLNode<K, V>* node, const K& key) {
        if (!node) return nullptr;

        if (key == node->key) {
            return &node->value;
        } else if (key < node->key) {
            return search(node->left, key);
        } else {
            return search(node->right, key);
        }
    }

    int getSize(AVLNode<K, V>* node) {
        if (!node) return 0;
        return 1 + getSize(node->left) + getSize(node->right);
    }

    void inOrder(AVLNode<K, V>* node) {
        if (node) {
            inOrder(node->left);
            cout << "  " << node->key << " -> ";
            node->value.display();
            inOrder(node->right);
        }
    }

    void destroy(AVLNode<K, V>* node) {
        if (node) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        destroy(root);
    }

    void insert(const K& key, const V& value) {
        root = insert(root, key, value);
    }

    void remove(const K& key) {
        if (!contains(key)) {
            throw runtime_error("Error: Item not found!");
        }
        root = deleteNode(root, key);
    }

    V* find(const K& key) {
        return search(root, key);
    }

    bool contains(const K& key) {
        return search(root, key) != nullptr;
    }

    int getSize() {
        return getSize(root);
    }

    void display() {
        if (!root) {
            cout << "  Inventory is empty.\n";
            return;
        }
        cout << "  Inventory (sorted by name):\n";
        inOrder(root);
    }

    bool isEmpty() const {
        return root == nullptr;
    }
};

void demonstrateAVLTree() {
    cout << "\n--- 3.1 AVL Tree (Warehouse Inventory) ---\n";
    cout << "=== Interactive Inventory Management ===\n\n";

    AVLTree<string, GoodsSecure> inventory;

    cout << "--- Loading Existing Data ---\n";
    cout << "  Loading existing items into inventory...\n";

    vector<tuple<string, string, double>> existingItems = {
        {"Laptop", "Electronics", 2.5},
        {"Tablet", "Electronics", 1.2},
        {"Pallet", "Heavy", 50.0},
        {"Box", "General", 15.0},
        {"Screens", "Fragile", 8.0}
    };

    for (const auto& item : existingItems) {
        string name = get<0>(item);
        string type = get<1>(item);
        double weight = get<2>(item);
        try {
            inventory.insert(name, GoodsSecure(name, type, weight));
            cout << "  Loaded: " << name << " (" << type << ", " << weight << "kg)\n";
        } catch (const exception& e) {
            cout << "  Error loading " << name << ": " << e.what() << "\n";
        }
    }

    cout << "\n  Existing data loaded successfully!\n";
    cout << "  Total items: " << inventory.getSize() << "\n";

    int choice;
    string name, type;
    double weight;

    do {
        cout << "\n========================================\n";
        cout << "    WAREHOUSE INVENTORY MENU\n";
        cout << "========================================\n";
        cout << "  1. Add new item(s)\n";
        cout << "  2. Search for item(s)\n";
        cout << "  3. Delete item(s)\n";
        cout << "  4. Display all items (sorted)\n";
        cout << "  5. Check if item exists\n";
        cout << "  6. Display total items count\n";
        cout << "  7. Run Performance Benchmark\n";
        cout << "  0. Exit\n";
        cout << "========================================\n";

        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                int count = getValidInt("How many items do you want to add? ");
                if (count <= 0) {
                    cout << "  Invalid count. Please enter a positive number.\n";
                    break;
                }

                int addedCount = 0;
                for (int i = 0; i < count; i++) {
                    cout << "\n  Item " << i+1 << " of " << count << ":\n";
                    cout << "    Enter item name: ";
                    getline(cin, name);

                    if (name.empty()) {
                        cout << "    Error: Item name cannot be empty! Skipping...\n";
                        continue;
                    }

                    if (inventory.contains(name)) {
                        cout << "    Error: Item '" << name << "' already exists! Skipping...\n";
                        continue;
                    }

                    cout << "    Enter item type: ";
                    getline(cin, type);

                    if (type.empty()) {
                        cout << "    Error: Item type cannot be empty! Skipping...\n";
                        continue;
                    }

                    cout << "    Enter item weight (kg): ";
                    cin >> weight;

                    if (cin.fail() || weight <= 0) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "    Error: Invalid weight. Please enter a positive number.\n";
                        continue;
                    }
                    cin.ignore(1000, '\n');

                    try {
                        inventory.insert(name, GoodsSecure(name, type, weight));
                        cout << "    Item '" << name << "' added successfully.\n";
                        addedCount++;
                    } catch (const exception& e) {
                        cout << "    Error: " << e.what() << endl;
                    }
                }

                cout << "\n  Added " << addedCount << " item(s) successfully.\n";
                cout << "  Total items now: " << inventory.getSize() << "\n";
                break;
            }

            case 2: {
                int count = getValidInt("How many items do you want to search? ");
                if (count <= 0) {
                    cout << "  Invalid count. Please enter a positive number.\n";
                    break;
                }

                int foundCount = 0;
                for (int i = 0; i < count; i++) {
                    cout << "\n  Search " << i+1 << " of " << count << ":\n";
                    cout << "    Enter item name to search: ";
                    getline(cin, name);

                    if (name.empty()) {
                        cout << "    Error: Item name cannot be empty! Skipping...\n";
                        continue;
                    }

                    GoodsSecure* found = inventory.find(name);
                    if (found) {
                        cout << "    Found: ";
                        found->display();
                        foundCount++;
                    } else {
                        cout << "    Item '" << name << "' not found.\n";
                    }
                }

                cout << "\n  Found " << foundCount << " item(s) out of " << count << " searched.\n";
                break;
            }

            case 3: {
                int count = getValidInt("How many items do you want to delete? ");
                if (count <= 0) {
                    cout << "  Invalid count. Please enter a positive number.\n";
                    break;
                }

                int deletedCount = 0;
                for (int i = 0; i < count; i++) {
                    cout << "\n  Delete " << i+1 << " of " << count << ":\n";
                    cout << "    Enter item name to delete: ";
                    getline(cin, name);

                    if (name.empty()) {
                        cout << "    Error: Item name cannot be empty! Skipping...\n";
                        continue;
                    }

                    if (!inventory.contains(name)) {
                        cout << "    Item '" << name << "' not found. Skipping...\n";
                        continue;
                    }

                    inventory.remove(name);
                    cout << "    Item '" << name << "' deleted successfully.\n";
                    deletedCount++;
                }

                cout << "\n  Deleted " << deletedCount << " item(s) successfully.\n";
                cout << "  Total items now: " << inventory.getSize() << "\n";
                break;
            }

            case 4: {
                cout << "\n--- All Inventory Items (Sorted by Name) ---\n";
                if (inventory.isEmpty()) {
                    cout << "  Inventory is empty.\n";
                } else {
                    inventory.display();
                    cout << "\n  Total items: " << inventory.getSize() << "\n";
                }
                break;
            }

            case 5: {
                cout << "\n--- Check Item Exists ---\n";
                cout << "Enter item name: ";
                getline(cin, name);

                if (name.empty()) {
                    cout << "  Error: Item name cannot be empty!\n";
                    break;
                }

                cout << "  Item '" << name << "': "
                     << (inventory.contains(name) ? "EXISTS" : "DOES NOT EXIST") << endl;
                break;
            }

            case 6: {
                cout << "\n--- Total Items ---\n";
                cout << "  Total items in inventory: " << inventory.getSize() << endl;
                break;
            }

            case 7: {
                cout << "\n--- Performance Benchmark ---\n";
                cout << "=== High-Speed Data Retrieval Test ===\n\n";

                // Use a separate tree to avoid duplicate key errors
                AVLTree<string, GoodsSecure> benchTree;

                cout << "Step 1: Inserting 10,000 items...\n";
                auto start = high_resolution_clock::now();

                for (int i = 0; i < 10000; i++) {
                    string itemName = "Item_" + to_string(i);
                    benchTree.insert(itemName, GoodsSecure(itemName, "General", 10.0 + (i % 100)));
                }

                auto end = high_resolution_clock::now();
                auto insertTime = duration_cast<milliseconds>(end - start);
                cout << "  Inserted 10,000 items in " << insertTime.count() << " ms\n";

                cout << "\nStep 2: Performing 1,000 random searches...\n";
                srand(time(0));
                start = high_resolution_clock::now();

                int foundCount = 0;
                for (int i = 0; i < 1000; i++) {
                    int randomIndex = rand() % 10000;
                    string searchKey = "Item_" + to_string(randomIndex);
                    GoodsSecure* found = benchTree.find(searchKey);
                    if (found) foundCount++;
                }

                end = high_resolution_clock::now();
                auto searchTime = duration_cast<microseconds>(end - start);
                double avgSearchTime = searchTime.count() / 1000.0;

                cout << "  Performed 1,000 searches in " << searchTime.count() << " μs\n";
                cout << "  Average search time: " << avgSearchTime << " μs\n";
                cout << "  Items found: " << foundCount << "/1000\n";

                cout << "\n========================================\n";
                cout << "CONCLUSION\n";
                cout << "========================================\n";
                cout << "  This proves the AVL tree retrieves data in O(log n) time,\n";
                cout << "  which is critical for a fast warehouse system.\n";
                cout << "========================================\n";
                break;
            }

            case 0: {
                cout << "\nExiting inventory system...\n";
                break;
            }

            default: {
                cout << "\n  Invalid choice. Please enter 0-7.\n";
                break;
            }
        }

    } while (choice != 0);

    cout << "\n========================================\n";
    cout << "Inventory Management Complete.\n";
    cout << "========================================\n";
}

// ============================================
// Task 3.2 — Error Handling Test Report
// ============================================

void runErrorHandlingTests() {
    cout << "\n========================================\n";
    cout << "ERROR HANDLING TEST REPORT\n";
    cout << "========================================\n\n";

    AVLTree<string, GoodsSecure> inventory;
    int passed = 0;
    int total = 0;

    auto runTest = [&](string testName, bool result, string expected, string actual) {
        total++;
        if (result) {
            passed++;
            cout << "  [PASS] ";
        } else {
            cout << "  [FAIL] ";
        }
        cout << testName << "\n";
        cout << "         Expected: " << expected << "\n";
        cout << "         Actual:   " << actual << "\n\n";
    };

    cout << "--- TEST 1: Add Valid Item ---\n";
    try {
        GoodsSecure item("Laptop", "Electronics", 2.5);
        inventory.insert("Laptop", item);
        runTest("Add valid item", true, "Success", "Item added successfully");
    } catch (const exception& e) {
        runTest("Add valid item", false, "Success", e.what());
    }

    cout << "--- TEST 2: Add Duplicate Item ---\n";
    try {
        GoodsSecure item("Laptop", "Electronics", 3.0);
        inventory.insert("Laptop", item);
        runTest("Add duplicate item", false, "Error: Duplicate key", "Item inserted (duplicate allowed)");
    } catch (const exception& e) {
        runTest("Add duplicate item", true, "Error: Duplicate key", e.what());
    }

    cout << "--- TEST 3: Add Item with Empty Name ---\n";
    try {
        GoodsSecure item("", "Electronics", 2.5);
        inventory.insert("", item);
        runTest("Add item with empty name", false, "Error: Name cannot be empty", "Item added");
    } catch (const exception& e) {
        runTest("Add item with empty name", true, "Error: Name cannot be empty", e.what());
    }

    cout << "--- TEST 4: Add Item with Negative Weight ---\n";
    try {
        GoodsSecure item("Box", "General", -10.0);
        inventory.insert("Box", item);
        runTest("Add item with negative weight", false, "Error: Weight must be positive", "Item added");
    } catch (const exception& e) {
        runTest("Add item with negative weight", true, "Error: Weight must be positive", e.what());
    }

    cout << "--- TEST 5: Add Item with Zero Weight ---\n";
    try {
        GoodsSecure item("Box", "General", 0.0);
        inventory.insert("Box", item);
        runTest("Add item with zero weight", false, "Error: Weight must be positive", "Item added");
    } catch (const exception& e) {
        runTest("Add item with zero weight", true, "Error: Weight must be positive", e.what());
    }

    cout << "--- TEST 6: Search for Existing Item ---\n";
    try {
        GoodsSecure item1("Tablet", "Electronics", 1.2);
        inventory.insert("Tablet", item1);

        GoodsSecure* found = inventory.find("Tablet");
        if (found) {
            runTest("Search for existing item", true, "Found: Tablet", "Found: Tablet");
        } else {
            runTest("Search for existing item", false, "Found: Tablet", "Not found");
        }
    } catch (const exception& e) {
        runTest("Search for existing item", false, "Found: Tablet", e.what());
    }

    cout << "--- TEST 7: Search for Missing Item ---\n";
    try {
        GoodsSecure* found = inventory.find("Printer");
        if (found) {
            runTest("Search for missing item", false, "Not found", "Found: Printer");
        } else {
            runTest("Search for missing item", true, "Not found", "Not found");
        }
    } catch (const exception& e) {
        runTest("Search for missing item", false, "Not found", e.what());
    }

    cout << "--- TEST 8: Delete Existing Item ---\n";
    try {
        GoodsSecure item("Pallet", "Heavy", 50.0);
        inventory.insert("Pallet", item);

        inventory.remove("Pallet");
        if (!inventory.contains("Pallet")) {
            runTest("Delete existing item", true, "Item deleted", "Item not found after deletion");
        } else {
            runTest("Delete existing item", false, "Item deleted", "Item still exists");
        }
    } catch (const exception& e) {
        runTest("Delete existing item", false, "Item deleted", e.what());
    }

    cout << "--- TEST 9: Delete Missing Item ---\n";
    try {
        inventory.remove("NonExistent");
        runTest("Delete missing item", false, "Error or no effect", "Operation completed (no error)");
    } catch (const exception& e) {
        runTest("Delete missing item", true, "Error: Item not found", e.what());
    }

    cout << "--- TEST 10: Add Valid Item After Duplicate Check ---\n";
    try {
        if (!inventory.contains("Screens")) {
            GoodsSecure item("Screens", "Fragile", 8.0);
            inventory.insert("Screens", item);
            runTest("Add valid item after duplicate check", true, "Success", "Item added");
        } else {
            runTest("Add valid item after duplicate check", false, "Success", "Item already exists");
        }
    } catch (const exception& e) {
        runTest("Add valid item after duplicate check", false, "Success", e.what());
    }

    cout << "\n========================================\n";
    cout << "TEST SUMMARY\n";
    cout << "========================================\n";
    cout << "  Total Tests: " << total << "\n";
    cout << "  Passed:      " << passed << "\n";
    cout << "  Failed:      " << (total - passed) << "\n";
    cout << "  Pass Rate:   " << (passed * 100 / total) << "%\n";
    cout << "========================================\n";

    cout << "\nAll tests completed.\n";
}

// ============================================
// Main
// ============================================

int main() {
    cout << "Swift-Load Logistics — Data Structures & Algorithms\n";
    cout << "Unit 19 | Task 1, Task 2, Task 3.1 & Task 3.2\n";
    cout << "====================================================\n";

    cout << "\n========================================\n";
    cout << "TASK 1 — System Architecture\n";
    cout << "========================================\n";

    demonstrateGoodsStruct();
    demonstrateFIFOQueue();
    demonstrateSorting();
    demonstrateEncapsulation();

    cout << "\n========================================\n";
    cout << "TASK 2 — Operational Optimization\n";
    cout << "========================================\n";

    demonstrateCallStack();
    demonstrateStackADT();
    demonstrateBigO();
    demonstrateEfficiencyMeasurement();
    demonstrateListTradeoff();

    cout << "\n========================================\n";
    cout << "TASK 3 — Implementation\n";
    cout << "========================================\n";

    demonstrateAVLTree();

    cout << "\n========================================\n";
    cout << "TASK 3.2 — Error Handling Test Report\n";
    cout << "========================================\n";

    runErrorHandlingTests();

    cout << "\n====================================================\n";
    cout << "All demonstrations complete.\n";
    cout << "====================================================\n";

    cout << "\nPress Enter to exit...";
    cin.get();
    cin.get();

    return 0;
}
