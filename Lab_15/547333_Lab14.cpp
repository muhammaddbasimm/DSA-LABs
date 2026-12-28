// Muhammad Basim | CMS 547333 | BSDS 3A | DSA Lab 15
// Build: g++ -std=c++11 547333_Lab14.cpp -o lab15
// Run: .\lab15.exe (Windows) or ./lab15 (Linux)
//
// Review:
// DELETED may precede a displaced key. EMPTY ends a search because insertion
// would have used that slot before proceeding further along the same path.
// Squares modulo 11 repeat, so quadratic probing can miss free slots.
// Linear probing advances by one and covers every slot before repeating.
// The second hash selects a key-specific fixed stride. Each stride 1..7
// is coprime to 11, giving 11 distinct positions before the first repeat.
// Load factor = stored keys / table size (excluding deleted markers).
// Higher loads tend to lengthen chains or increase probes. Chains can
// exceed load 1. Worst-case search: O(n) for n keys in one chain,
// O(m) for open addressing with m slots and a limit of m inspections.

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

int checks = 0, failures = 0;

template<class T>
void check(string label, T expected, T actual) {
    ++checks;
    if (expected != actual) ++failures;
    cout << left << setw(22) << label << " expected " << setw(7) << expected
         << " actual " << setw(7) << actual
         << (expected == actual ? " PASS" : " FAIL") << '\n';
}

class Chaining {
    vector<vector<int>> table;
    int count = 0;
public:
    Chaining() : table(7) {}
    bool insertKey(int key) {
        if (key < 0) return false;
        table[key % 7].push_back(key);
        ++count;
        return true;
    }
    bool searchKey(int key) const {
        if (key < 0) return false;
        for (int value : table[key % 7])
            if (value == key) return true;
        return false;
    }
    bool removeKey(int key) {
        if (key < 0) return false;
        auto& bucket = table[key % 7];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (*it == key) {
                // Vector erase may shift all later elements: O(bucket size).
                bucket.erase(it);
                --count;
                return true;
            }
        }
        return false;
    }
    int size() const { return count; }
    double load() const { return double(count) / table.size(); }
    void displayTable() const {
        for (int i = 0; i < 7; ++i) {
            cout << "Bucket " << i;
            if (table[i].empty()) cout << "  EMPTY";
            for (int k : table[i]) cout << " -> " << k;
            cout << '\n';
        }
    }
};

enum Method { Linear, Quadratic, DoubleHash };
class OpenTable {
    static const int m = 11, EMPTY = -1, DELETED = -2;
    int slots[m];
    Method method;
    int count = 0;
    vector<int> path;

    // All operations use the same bounded probe sequence.
    int locate(int key, bool inserting) {
        path.clear();
        if (key < 0) return -1;
        int home = key % m, step = 7 - key % 7;
        for (int i = 0; i < m; ++i) {
            int offset = (method == Quadratic ? i*i :
                          method == DoubleHash ? i*step : i);
            int pos = (home + offset) % m;
            path.push_back(pos);
            int value = slots[pos];
            if (inserting) {
                // The lab guarantees that the new key is absent.
                if (value == EMPTY || value == DELETED) return pos;
            } else {
                if (value == key) return pos;
                if (value == EMPTY) return -1;
            }
        }
        return -1;
    }
public:
    explicit OpenTable(Method type) : method(type) {
        for (int& slot : slots) slot = EMPTY;
    }
    bool insertKey(int key) {
        int pos = locate(key, true);
        if (pos < 0) return false;
        slots[pos] = key;
        ++count;
        return true;
    }
    int searchKey(int key) { return locate(key, false); }
    bool removeKey(int key) {
        int pos = searchKey(key);
        if (pos < 0) return false;
        slots[pos] = DELETED;
        --count;
        return true;
    }
    int probes() const { return int(path.size()); }
    double load() const { return double(count) / m; }
    void trace(int key) const {
        cout << "  ";
        if (method == DoubleHash)
            cout << "h1=" << key % m << " h2=" << 7-key%7 << "  ";
        cout << "Visited";
        for (int i : path) cout << ' ' << i;
        cout << "  (" << probes() << " probes)\n";
    }
    void displayTable() const {
        for (int i = 0; i < m; ++i) {
            string value = slots[i] == EMPTY ? "EMPTY" :
                           slots[i] == DELETED ? "DELETED" : to_string(slots[i]);
            cout << right << setw(2) << i << ": " << left << setw(9) << value;
            if (i == 3 || i == 7 || i == 10) cout << '\n';
        }
        cout << "Keys = " << count << "   Load = " << load() << '\n';
    }
};

void insertTest(OpenTable& t, int key, bool expected = true) {
    check("Insert " + to_string(key), expected, t.insertKey(key));
    t.trace(key);
}
void searchTest(OpenTable& t, int key, int index) {
    check("Search " + to_string(key), index, t.searchKey(key));
    t.trace(key);
}
void deleteTest(OpenTable& t, int key, bool expected = true) {
    check("Delete " + to_string(key), expected, t.removeKey(key));
    t.trace(key);
}

void boundaries(Method method) {
    cout << "\nFresh table: empty and full cases\n";
    OpenTable t(method);
    searchTest(t, 5, -1);
    deleteTest(t, 5, false);
    int filled = 0;
    for (int i = 0; i < 11; ++i)
        if (t.insertKey(i)) ++filled;
    check("Insert 0 through 10", 11, filled);
    insertTest(t, 11, false);
    check("Full table probes", 11, t.probes());
    deleteTest(t, 0);
    insertTest(t, 11);
    searchTest(t, 11, 0);
    t.displayTable();
}

// Each call starts with a fresh table for a fair comparison.
void compare(Method method, int expected) {
    OpenTable t(method);
    int total = 0;
    for (int k : {4,15,26,37,48,59,70}) {
        insertTest(t, k, method != Quadratic || k != 70);
        total += t.probes();
    }
    check("Total probes", expected, total);
    t.displayTable();
    if (method == Quadratic) {
        cout << "Unreachable empty slots: 0 1 3 6 10\n";
        deleteTest(t, 15);
        searchTest(t, 59, 7);
        insertTest(t, 70);
        searchTest(t, 70, 5);
        searchTest(t, 81, -1);
        check("Missing key probes", 11, t.probes());
        t.displayTable();
    } else if (method == DoubleHash) {
        searchTest(t, 70, 0);
        searchTest(t, 81, -1);
        deleteTest(t, 4);
        searchTest(t, 4, -1);
        searchTest(t, 70, 0);
        t.displayTable();
    }
}

int main() {
    cout << boolalpha << fixed << setprecision(3);
    cout << "TASK 1   Separate chaining\n";
    Chaining c;
    for (int k : {7,18,25,10,15,20})
        check("Insert " + to_string(k), true, c.insertKey(k));
    c.displayTable();
    check("Keys before", 6, c.size());
    check("Load before", 6.0/7, c.load());
    check("Search 25", true, c.searchKey(25));
    check("Search 99", false, c.searchKey(99));
    check("Delete 25", true, c.removeKey(25));
    check("Search 25 again", false, c.searchKey(25));
    check("Delete 99", false, c.removeKey(99));
    check("Keys after", 5, c.size());
    check("Load after", 5.0/7, c.load());
    c.displayTable();

    cout << "\nTASK 2   Linear probing\n";
    OpenTable linear(Linear);
    for (int k : {10,21,32}) insertTest(linear, k);
    deleteTest(linear, 21);
    linear.displayTable();
    searchTest(linear, 32, 1);
    insertTest(linear, 43);
    searchTest(linear, 43, 0);
    searchTest(linear, 99, -1);
    linear.displayTable();
    boundaries(Linear);
    cout << "\nLinear probing: comparison run\n";
    compare(Linear, 28);
    cout << "\nTASK 3   Quadratic probing\n";
    compare(Quadratic, 32);
    cout << "\nTASK 4   Double hashing\n";
    compare(DoubleHash, 13);
    boundaries(DoubleHash);
    cout << "\nChecks: " << checks << "   Failures: " << failures << '\n';
    return failures ? 1 : 0;
}

