// Lab 12 - Task 2: Graph construction, BFS, DFS and cycle detection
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
using namespace std;

class Graph {
  int n;
  vector<vector<int>> adj;  // adjacency list

  void dfsVisit(int u, vector<bool>& seen, vector<int>& order) {
    seen[u] = true;
    order.push_back(u);
    for (int v : adj[u])
      if (!seen[v]) dfsVisit(v, seen, order);
  }

  // DFS that remembers the parent. Reaching a visited node that is not
  // the parent means there is a second path to it, so a cycle exists.
  bool dfsCycle(int u, int parent, vector<bool>& seen) {
    seen[u] = true;
    for (int v : adj[u]) {
      if (!seen[v]) {
        if (dfsCycle(v, u, seen)) return true;
      } else if (v != parent) {
        cout << "  Back edge found: " << u << " - " << v << "\n";
        return true;
      }
    }
    return false;
  }

public:
  Graph(int vertices) : n(vertices), adj(vertices) {}

  bool addEdge(int u, int v) {
    if (u < 0 || v < 0 || u >= n || v >= n) return false;
    adj[u].push_back(v);
    adj[v].push_back(u);  // undirected
    return true;
  }

  void printAdjList() {
    cout << "\nAdjacency List:\n";
    for (int u = 0; u < n; u++) {
      cout << "  " << u << " ->";
      if (adj[u].empty()) cout << " (none)";
      for (int v : adj[u]) cout << " " << v;
      cout << "\n";
    }
  }

  vector<int> bfs(int s) {
    vector<bool> seen(n, false);
    vector<int> order;
    queue<int> q;
    seen[s] = true;
    q.push(s);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      order.push_back(u);
      for (int v : adj[u]) {
        if (!seen[v]) {
          seen[v] = true;
          q.push(v);
        }
      }
    }
    return order;
  }

  vector<int> dfs(int s) {
    vector<bool> seen(n, false);
    vector<int> order;
    dfsVisit(s, seen, order);
    return order;
  }

  // Checks every component, so a cycle in a part not reachable from
  // the start vertex is still found.
  bool hasCycle() {
    vector<bool> seen(n, false);
    for (int u = 0; u < n; u++)
      if (!seen[u] && dfsCycle(u, -1, seen)) return true;
    return false;
  }

  void printComponents() {
    vector<bool> seen(n, false);
    int count = 0;
    cout << "\nConnected Components:\n";
    for (int u = 0; u < n; u++) {
      if (seen[u]) continue;
      vector<int> comp;
      dfsVisit(u, seen, comp);
      cout << "  Component " << ++count << ": ";
      for (int x : comp) cout << x << " ";
      cout << "\n";
    }
    cout << "  Total components: " << count << "\n";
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

void printOrder(const string& label, const vector<int>& order) {
  cout << label;
  for (size_t i = 0; i < order.size(); i++)
    cout << order[i] << (i + 1 < order.size() ? " -> " : "\n");
}

int main() {
  int n, e;
  cout << "===== Task 2: Graph Traversal and Cycle Detection =====\n";
  cout << "Enter number of vertices (N): ";
  n = readInt();
  cout << "Enter number of edges (E): ";
  e = readInt();

  Graph g(n);
  cout << "Enter " << e << " edges as pairs (u v), vertices 0 to " << n - 1 << ":\n";
  for (int i = 0; i < e; i++) {
    int u, v;
    u = readInt(false);
    v = readInt();
    if (!g.addEdge(u, v)) {
      cout << "  Invalid edge, try again\n";
      i--;
    }
  }

  g.printAdjList();

  int s;
  cout << "\nEnter starting vertex: ";
  s = readInt();
  while (s < 0 || s >= n) {
    cout << "Invalid vertex, enter 0 to " << n - 1 << ": ";
    s = readInt();
  }

  cout << "\n";
  printOrder("BFS order from " + to_string(s) + ": ", g.bfs(s));
  printOrder("DFS order from " + to_string(s) + ": ", g.dfs(s));

  g.printComponents();

  cout << "\nCycle check (DFS with parent tracking):\n";
  if (g.hasCycle()) cout << ">> Cycle Detected in Graph\n";
  else cout << ">> No Cycle Found in Graph\n";
  return 0;
}
