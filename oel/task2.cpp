// CS-250 Lab 14 (OEL) - Task 2: Sort the columns of a 2D array by one row
// Muhammad Basim, 547333, BSDS 3A
// Merge sort on column indices, then rebuild each row in that order.
// Time O(c log c + r * c), extra space O(c).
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

// Merges two sorted halves of order[]. Ties take the left one (stable).
void mergeHalves(vector<int>& order, const vector<int>& key, int lo, int mid, int hi, bool asc) {
  vector<int> merged;
  int i = lo, j = mid + 1;
  while (i <= mid && j <= hi) {
    int a = key[order[i]], b = key[order[j]];
    bool takeRight = asc ? b < a : b > a;
    merged.push_back(takeRight ? order[j++] : order[i++]);
  }
  while (i <= mid) merged.push_back(order[i++]);
  while (j <= hi) merged.push_back(order[j++]);
  for (int k = 0; k < (int)merged.size(); k++) order[lo + k] = merged[k];
}

void mergeSort(vector<int>& order, const vector<int>& key, int lo, int hi, bool asc) {
  if (lo >= hi) return;
  int mid = lo + (hi - lo) / 2;
  mergeSort(order, key, lo, mid, asc);
  mergeSort(order, key, mid + 1, hi, asc);
  mergeHalves(order, key, lo, mid, hi, asc);
}

// Sorts whole columns so that the chosen row ends up in order.
void sortColumns(vector<vector<int>>& m, int row, bool asc) {
  int cols = m[0].size();
  vector<int> order(cols);
  for (int c = 0; c < cols; c++) order[c] = c;
  mergeSort(order, m[row], 0, cols - 1, asc);
  for (vector<int>& line : m) {
    vector<int> old = line;
    for (int c = 0; c < cols; c++) line[c] = old[order[c]];
  }
}

void printMatrix(const vector<vector<int>>& m) {
  for (const vector<int>& line : m) {
    for (int x : line) cout << x << "\t";
    cout << "\n";
  }
}

int main() {
  int rows = readInt("Rows: ", 1, 1000);
  int cols = readInt("Columns: ", 1, 1000);
  vector<vector<int>> m(rows, vector<int>(cols));
  cout << "Enter the elements row by row:\n";
  for (vector<int>& line : m)
    for (int& x : line)
      x = readInt("", numeric_limits<int>::min(), numeric_limits<int>::max());
  int row = readInt("Row index to sort by (0 to " + to_string(rows - 1) + "): ", 0, rows - 1);
  bool asc = readInt("1 = Ascending, 2 = Descending: ", 1, 2) == 1;

  cout << "\nOriginal array:\n";
  printMatrix(m);
  sortColumns(m, row, asc);
  cout << "\nColumns sorted by row " << row << (asc ? " (ascending):\n" : " (descending):\n");
  printMatrix(m);
  return 0;
}
