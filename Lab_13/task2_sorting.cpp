#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Student {
  string name;
  int marks;
};

const int N = 8;

void printList(Student arr[], int n) {
  cout << "  " << left << setw(4) << "#" << setw(12) << "Name" << "Marks\n";
  cout << "  ----------------------\n";
  for (int i = 0; i < n; i++) {
    cout << "  " << left << setw(4) << i + 1 << setw(12) << arr[i].name << arr[i].marks << "\n";
  }
}

void copyList(Student src[], Student dst[], int n) {
  for (int i = 0; i < n; i++) dst[i] = src[i];
}

void bubbleSort(Student arr[], int n, long &comps, long &swaps) {
  comps = 0;
  swaps = 0;
  for (int i = 0; i < n - 1; i++) {
    bool swapped = false;
    for (int j = 0; j < n - 1 - i; j++) {
      comps++;
      if (arr[j].marks < arr[j + 1].marks) {
        swap(arr[j], arr[j + 1]);
        swaps++;
        swapped = true;
      }
    }
    if (!swapped) break;
  }
}

void selectionSort(Student arr[], int n, long &comps, long &swaps) {
  comps = 0;
  swaps = 0;
  for (int i = 0; i < n - 1; i++) {
    int maxIdx = i;
    for (int j = i + 1; j < n; j++) {
      comps++;
      if (arr[j].marks > arr[maxIdx].marks) maxIdx = j;
    }
    if (maxIdx != i) {
      swap(arr[i], arr[maxIdx]);
      swaps++;
    }
  }
}

void insertionSort(Student arr[], int n, long &comps, long &swaps) {
  comps = 0;
  swaps = 0;
  for (int i = 1; i < n; i++) {
    int j = i;
    while (j > 0) {
      comps++;
      if (arr[j - 1].marks < arr[j].marks) {
        swap(arr[j - 1], arr[j]);
        swaps++;
        j--;
      } else {
        break;
      }
    }
  }
}

void report(const string &name, Student arr[], int n, long comps, long swaps) {
  cout << "\n--- " << name << " (Descending by Marks) ---\n";
  printList(arr, n);
  cout << "  Comparisons: " << comps << "   Swaps: " << swaps << "\n";
}

int main() {
  Student original[N] = {
    {"Ali", 72}, {"Sara", 88}, {"Hamza", 65}, {"Ayesha", 91},
    {"Usman", 58}, {"Fatima", 79}, {"Bilal", 84}, {"Zainab", 70}
  };

  cout << "===== Task 2: Student Result Processing and Sorting =====\n";
  cout << "\nOriginal (Unsorted) List:\n";
  printList(original, N);

  Student b[N], s[N], ins[N];
  copyList(original, b, N);
  copyList(original, s, N);
  copyList(original, ins, N);

  long bc, bs, sc, ss, ic, is;
  bubbleSort(b, N, bc, bs);
  selectionSort(s, N, sc, ss);
  insertionSort(ins, N, ic, is);

  report("Bubble Sort", b, N, bc, bs);
  report("Selection Sort", s, N, sc, ss);
  report("Insertion Sort", ins, N, ic, is);

  cout << "\n===== Comparison Summary =====\n";
  cout << "  " << left << setw(18) << "Algorithm" << setw(14) << "Comparisons" << "Swaps\n";
  cout << "  " << setw(18) << "Bubble Sort" << setw(14) << bc << bs << "\n";
  cout << "  " << setw(18) << "Selection Sort" << setw(14) << sc << ss << "\n";
  cout << "  " << setw(18) << "Insertion Sort" << setw(14) << ic << is << "\n";

  string leastSwaps = "Bubble Sort";
  long minS = bs;
  if (ss < minS) { minS = ss; leastSwaps = "Selection Sort"; }
  if (is < minS) { minS = is; leastSwaps = "Insertion Sort"; }

  string mostComps = "Bubble Sort";
  long maxC = bc;
  if (sc > maxC) { maxC = sc; mostComps = "Selection Sort"; }
  if (ic > maxC) { maxC = ic; mostComps = "Insertion Sort"; }

  cout << "\n===== Conclusion =====\n";
  cout << "1. Least swaps: " << leastSwaps << " (" << minS << " swaps). Selection Sort does at most N-1 swaps.\n";
  cout << "2. Most comparisons: " << mostComps << " (" << maxC << " comparisons).\n";
  cout << "3. For small N, Insertion Sort is preferred: simple, stable, in-place,\n";
  cout << "   and it stops early on nearly sorted data.\n";
  return 0;
}
