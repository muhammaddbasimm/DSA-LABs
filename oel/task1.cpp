// CS-250 Lab 14 (OEL) - Task 1: Convert an array into a heap
// Muhammad Basim, 547333, BSDS 3A
// Bottom-up build with heapify-down. Time O(n), extra space O(1).
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

// Reads an integer in [low, high], asking again on bad input.
int readInt(const string& prompt, int low, int high) {
  int x;
  while (true) {
    cout << prompt;
    if (cin >> x && x >= low && x <= high) return x;
    if (cin.eof()) exit(1);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input, try again.\n";
  }
}

// True if a must sit above b in the chosen heap.
bool comesFirst(int a, int b, bool minHeap) {
  return minHeap ? a < b : a > b;
}

// Moves a[i] down until neither child should be above it.
void heapifyDown(vector<int>& a, int n, int i, bool minHeap) {
  while (2 * i + 1 < n) {
    int child = 2 * i + 1;
    if (child + 1 < n && comesFirst(a[child + 1], a[child], minHeap)) child++;
    if (!comesFirst(a[child], a[i], minHeap)) return;
    int temp = a[i];
    a[i] = a[child];
    a[child] = temp;
    i = child;
  }
}

// Starts at the last non-leaf node and works back to the root.
void buildHeap(vector<int>& a, bool minHeap) {
  int n = a.size();
  for (int i = n / 2 - 1; i >= 0; i--) heapifyDown(a, n, i, minHeap);
}

// Checks every node against its parent.
bool isHeap(const vector<int>& a, bool minHeap) {
  for (int i = 1; i < (int)a.size(); i++)
    if (comesFirst(a[i], a[(i - 1) / 2], minHeap)) return false;
  return true;
}

void printArray(const vector<int>& a) {
  for (int x : a) cout << x << " ";
  cout << "\n";
}

void printLevels(const vector<int>& a) {
  int n = a.size();
  for (int start = 0, level = 0; start < n; start = 2 * start + 1, level++) {
    cout << "  Level " << level << ": ";
    for (int i = start; i < n && i < 2 * start + 1; i++) cout << a[i] << " ";
    cout << "\n";
  }
}

int main() {
  int n = readInt("Number of elements: ", 1, 100000);
  vector<int> a(n);
  cout << "Enter " << n << " integers:\n";
  for (int& x : a)
    x = readInt("", numeric_limits<int>::min(), numeric_limits<int>::max());
  bool minHeap = readInt("1 = Min-Heap, 2 = Max-Heap: ", 1, 2) == 1;

  cout << "\nOriginal array: ";
  printArray(a);
  buildHeap(a, minHeap);
  cout << (minHeap ? "Min-Heap array: " : "Max-Heap array: ");
  printArray(a);
  printLevels(a);
  cout << "Heap property check: " << (isHeap(a, minHeap) ? "passed" : "failed") << "\n";
  return 0;
}
