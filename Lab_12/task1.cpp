// Lab 12 - Task 1: Self-healing AVL tree with top-k queries
// Muhammad Basim | 547333 | BSDS 3A | CS-250
#include <iostream>
#include <cstdio>
#ifdef _WIN32
#include <io.h>
#define STDIN_IS_TTY _isatty(_fileno(stdin))
#else
#include <unistd.h>
#define STDIN_IS_TTY isatty(fileno(stdin))
#endif
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
using namespace std;

struct Node {
  int key;
  int height;
  Node* left;
  Node* right;
  Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
  Node* root = nullptr;

  int h(Node* n) { return n ? n->height : 0; }
  int balance(Node* n) { return n ? h(n->left) - h(n->right) : 0; }
  void update(Node* n) { n->height = 1 + max(h(n->left), h(n->right)); }

  Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
  }

  Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
  }

  // Heals node n if it became unbalanced. Rotates only when |balance| > 1.
  Node* heal(Node* n) {
    update(n);
    int b = balance(n);
    if (b > 1 && balance(n->left) >= 0) {
      cout << "  [heal] LL case at " << n->key << " -> right rotation\n";
      return rotateRight(n);
    }
    if (b > 1) {
      cout << "  [heal] LR case at " << n->key << " -> left-right rotation\n";
      n->left = rotateLeft(n->left);
      return rotateRight(n);
    }
    if (b < -1 && balance(n->right) <= 0) {
      cout << "  [heal] RR case at " << n->key << " -> left rotation\n";
      return rotateLeft(n);
    }
    if (b < -1) {
      cout << "  [heal] RL case at " << n->key << " -> right-left rotation\n";
      n->right = rotateRight(n->right);
      return rotateLeft(n);
    }
    return n;
  }

  Node* insert(Node* n, int key, bool& ok) {
    if (!n) { ok = true; return new Node(key); }
    if (key < n->key) n->left = insert(n->left, key, ok);
    else if (key > n->key) n->right = insert(n->right, key, ok);
    else { ok = false; return n; }  // duplicates ignored
    return heal(n);
  }

  Node* minNode(Node* n) {
    while (n->left) n = n->left;
    return n;
  }

  Node* remove(Node* n, int key, bool& ok) {
    if (!n) { ok = false; return n; }
    if (key < n->key) n->left = remove(n->left, key, ok);
    else if (key > n->key) n->right = remove(n->right, key, ok);
    else {
      ok = true;
      if (!n->left || !n->right) {
        Node* child = n->left ? n->left : n->right;
        delete n;
        return child;
      }
      Node* succ = minNode(n->right);
      n->key = succ->key;
      n->right = remove(n->right, succ->key, ok);
    }
    return heal(n);
  }

  // Reverse inorder gives keys in descending order; stop after k.
  void topMax(Node* n, int k, vector<int>& out) {
    if (!n || (int)out.size() >= k) return;
    topMax(n->right, k, out);
    if ((int)out.size() < k) out.push_back(n->key);
    topMax(n->left, k, out);
  }

  // Inorder gives keys in ascending order; stop after k.
  void topMin(Node* n, int k, vector<int>& out) {
    if (!n || (int)out.size() >= k) return;
    topMin(n->left, k, out);
    if ((int)out.size() < k) out.push_back(n->key);
    topMin(n->right, k, out);
  }

  void inorder(Node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
  }

  void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
  }

public:
  ~AVLTree() { destroy(root); }

  bool empty() { return root == nullptr; }

  bool insert(int key) {
    bool ok = false;
    root = insert(root, key, ok);
    return ok;
  }

  bool remove(int key) {
    bool ok = false;
    root = remove(root, key, ok);
    return ok;
  }

  // Update = remove old value, insert new value, tree heals in both steps.
  bool updateKey(int oldKey, int newKey) {
    if (!remove(oldKey)) return false;
    insert(newKey);
    return true;
  }

  // criterion: 1 = maximum, 2 = minimum, 3 = sum (of the k largest)
  vector<int> topK(int k, int criterion) {
    vector<int> out;
    if (criterion == 2) topMin(root, k, out);
    else topMax(root, k, out);
    return out;
  }

  // Prints the tree level by level. "." marks an empty slot.
  void print() {
    if (!root) { cout << "  (empty tree)\n"; return; }
    queue<Node*> q;
    q.push(root);
    int level = 0, levels = root->height;
    while (level < levels) {
      int sz = q.size();
      cout << "  L" << level << ": ";
      for (int i = 0; i < sz; i++) {
        Node* n = q.front();
        q.pop();
        if (n) cout << n->key << "(bf " << balance(n) << ") ";
        else cout << ". ";
        q.push(n ? n->left : nullptr);
        q.push(n ? n->right : nullptr);
      }
      cout << "\n";
      level++;
    }
    cout << "  Inorder: ";
    inorder(root);
    cout << "| Height: " << root->height << "\n";
  }
};

// Reads one integer. When input comes from a file instead of the keyboard,
// the value is echoed so the output still shows what was entered.
int readInt(bool endOfLine = true) {
  static const bool piped = !STDIN_IS_TTY;
  int x;
  cin >> x;
  if (piped) cout << x << (endOfLine ? "\n" : " ");
  return x;
}

string criterionName(int c) {
  if (c == 1) return "Maximum";
  if (c == 2) return "Minimum";
  return "Sum";
}

int main() {
  AVLTree tree;
  int n;
  cout << "===== Task 1: Self-Healing AVL Tree (Top-k) =====\n";
  cout << "How many elements to insert? ";
  n = readInt();
  cout << "Enter " << n << " elements: ";
  vector<int> vals(n);
  for (int i = 0; i < n; i++) vals[i] = readInt(i == n - 1);

  cout << "\n--- Insertions ---\n";
  for (int v : vals) {
    cout << "Insert " << v << ":\n";
    if (!tree.insert(v)) cout << "  duplicate, skipped\n";
    tree.print();
  }

  cout << "\n--- Update ---\n";
  int oldKey, newKey;
  cout << "Enter value to update and its new value: ";
  oldKey = readInt(false);
  newKey = readInt();
  cout << "Update " << oldKey << " -> " << newKey << ":\n";
  if (tree.updateKey(oldKey, newKey)) {
    tree.print();
  } else {
    cout << "  " << oldKey << " not found\n";
  }

  int criterion, k;
  cout << "\nCriterion (1 = Maximum, 2 = Minimum, 3 = Sum): ";
  criterion = readInt();
  cout << "Enter k: ";
  k = readInt();

  vector<int> top = tree.topK(k, criterion);
  cout << "\n--- Query: top " << k << " by " << criterionName(criterion) << " ---\n";
  cout << "  Elements: ";
  long long sum = 0;
  for (int x : top) { cout << x << " "; sum += x; }
  cout << "\n";
  if (criterion == 3) cout << "  Sum of top " << k << " = " << sum << "\n";

  cout << "\n--- Deleting the top " << k << " elements ---\n";
  for (int x : top) {
    cout << "Delete " << x << ":\n";
    tree.remove(x);
    tree.print();
  }
  return 0;
}
