#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <set>
#include <utility>
using namespace std;

struct Edge {
  int u, v, w;
};

class Graph {
public:
  int n;
  vector<vector<pair<int, int>>> adj;
  vector<Edge> edges;

  Graph(int vertices) : n(vertices), adj(vertices) {}

  void addEdge(int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    edges.push_back({u, v, w});
  }

  void printAdjList() {
    cout << "Adjacency List Representation:\n";
    for (int i = 0; i < n; i++) {
      cout << "  " << i << " -> ";
      for (auto &p : adj[i]) cout << "(" << p.first << ", w=" << p.second << ") ";
      cout << "\n";
    }
  }
};

class DSU {
  vector<int> parent, rnk;
public:
  DSU(int n) : parent(n), rnk(n, 0) {
    for (int i = 0; i < n; i++) parent[i] = i;
  }

  int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return false;
    if (rnk[a] < rnk[b]) swap(a, b);
    parent[b] = a;
    if (rnk[a] == rnk[b]) rnk[a]++;
    return true;
  }
};

vector<Edge> prim(Graph &g, int start, int &cost) {
  vector<bool> inMST(g.n, false);
  vector<Edge> result;
  priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
  cost = 0;
  inMST[start] = true;
  for (auto &p : g.adj[start]) pq.push({p.second, {start, p.first}});
  while (!pq.empty() && (int)result.size() < g.n - 1) {
    int w = pq.top().first;
    int u = pq.top().second.first;
    int v = pq.top().second.second;
    pq.pop();
    if (inMST[v]) continue;
    inMST[v] = true;
    result.push_back({u, v, w});
    cost += w;
    for (auto &p : g.adj[v]) {
      if (!inMST[p.first]) pq.push({p.second, {v, p.first}});
    }
  }
  return result;
}

vector<Edge> kruskal(Graph &g, int &cost) {
  vector<Edge> sorted = g.edges;
  sort(sorted.begin(), sorted.end(), [](const Edge &a, const Edge &b) {
    return a.w < b.w;
  });
  DSU dsu(g.n);
  vector<Edge> result;
  cost = 0;
  for (auto &e : sorted) {
    if (dsu.unite(e.u, e.v)) {
      result.push_back(e);
      cost += e.w;
      if ((int)result.size() == g.n - 1) break;
    }
  }
  return result;
}

set<pair<int, int>> edgeSet(const vector<Edge> &mst) {
  set<pair<int, int>> s;
  for (auto &e : mst) s.insert({min(e.u, e.v), max(e.u, e.v)});
  return s;
}

void printMST(const string &name, const vector<Edge> &mst, int cost) {
  cout << "\n" << name << " - Edges selected (in order):\n";
  int i = 1;
  for (auto &e : mst) {
    cout << "  " << i++ << ". " << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
  }
  cout << "Total cost of MST (" << name << "): " << cost << "\n";
}

int main() {
  int n = 7;
  Graph g(n);
  g.addEdge(0, 1, 7);
  g.addEdge(0, 3, 5);
  g.addEdge(1, 2, 8);
  g.addEdge(1, 3, 9);
  g.addEdge(1, 4, 7);
  g.addEdge(2, 4, 5);
  g.addEdge(3, 4, 15);
  g.addEdge(3, 5, 6);
  g.addEdge(4, 5, 8);
  g.addEdge(4, 6, 9);
  g.addEdge(5, 6, 11);
  g.addEdge(2, 6, 9);

  cout << "===== Task 1: Minimum Spanning Tree (Prim vs Kruskal) =====\n";
  cout << "Vertices (N): " << n << "   Edges (E): " << g.edges.size() << "\n\n";
  g.printAdjList();

  int primCost, kruskalCost;
  vector<Edge> primMST = prim(g, 0, primCost);
  vector<Edge> kruskalMST = kruskal(g, kruskalCost);

  printMST("Prim's Algorithm", primMST, primCost);
  printMST("Kruskal's Algorithm", kruskalMST, kruskalCost);

  cout << "\n===== Comparison =====\n";
  cout << "Prim's cost: " << primCost << "   Kruskal's cost: " << kruskalCost << "\n";
  cout << "MST cost same? " << (primCost == kruskalCost ? "YES" : "NO") << "\n";
  bool sameEdges = edgeSet(primMST) == edgeSet(kruskalMST);
  cout << "Edge sets identical? " << (sameEdges ? "YES" : "NO") << "\n";
  if (!sameEdges) cout << "(Edge sets differ, but both are valid MSTs with equal cost.)\n";
  cout << "Note: order of selection differs - Prim grows one tree from vertex 0,\n";
  cout << "Kruskal picks the globally cheapest safe edge each time.\n";
  return 0;
}
