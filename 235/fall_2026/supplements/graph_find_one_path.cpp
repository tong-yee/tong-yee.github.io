// File name: graph_find_one_path.cpp
// Purpose: use an adjacency list to represent a graph,
// and use DFS and BFS to find paths between vertices.
// Preconditions:
// 1. Vertices are labeled consecutively starting from 'A'.
// 2. start and end must represent valid vertices.
// 3. All adjacency list entries must be valid vertex indices.
// name: Tong Yi
// email: ty680@hunter.cuny.edu
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm> // std::reverse

using Graph = std::vector<std::vector<int>>; // C++ 11 or higher, do not forget = 

void buildGraph(Graph& g);

// Find a path from start to end using DFS.
std::vector<int> dfs(const Graph& g, char start, char end);

std::vector<int> dfs(const Graph& g, int start, int end, std::vector<bool>& visited);

// Find out a shortest path from start to end, using BFS.
std::vector<int> bfs(const Graph& g, char start, char end);

void print(const std::vector<int>& onePath);

int main() {
  Graph g;
  buildGraph(g);

  std::vector<int> onePath = bfs(g, 'E', 'C');
  print(onePath); // E D C 

  std::vector<int> onePath2 = dfs(g, 'E', 'C');
  print(onePath2); // E D B A C

  return 0;
}

//      A
//    /   \  (A is adjacent to B and C)
//   B     C
//    \   /
//      D
//      |
//      E

void buildGraph(Graph& g) {
//  int capacity = 5;
//  g.reserve(capacity); 
//    // 5 vectors of integers, each represent a vector,
//    // reserve function only changes capacity, not size.
//
//  for (int i = 0; i < capacity; i++) {
//    std::vector<int> v;
//    g.push_back(v);
//  }

// The above statements can be replaced by the following two lines.
  g.clear();
  g.resize(5);

  g[0].push_back(1); // A - B
  g[0].push_back(2); // A - C

  g[1].push_back(0); // B - A
  g[1].push_back(3); // B - D

  g[2].push_back(0); // C - A
  g[2].push_back(3); // C - D

  g[3].push_back(1); // D - B
  g[3].push_back(2); // D - C
  g[3].push_back(4); // D - E

  g[4].push_back(3); // E - D
}

std::vector<int> dfs(const Graph& g, char start, char end) {
  std::vector<bool> visited(g.size(), false);
  std::vector<int> onePath = dfs(g, start - 'A', end - 'A', visited);
  std::reverse(onePath.begin(), onePath.end());
  return onePath;
}

// DFS: Mark a vertex when entering its recursive call.
std::vector<int> dfs(const Graph& g, int start, int end, std::vector<bool>& visited) {
  visited[start] = true;

  std::vector<int> onePath;
  if (start == end) {
    onePath.push_back(start);
    return onePath;
  }

  for (int i = 0; i < static_cast<int>(g[start].size()); ++i) {
    int curr = g[start][i];
    if (!visited[curr]) {
      std::vector<int> restPath = dfs(g, curr, end, visited);
      if (!restPath.empty()) {
        restPath.push_back(start); 
        return restPath;
      }
    }
  }

  return {};  
}

// BFS: Mark a vertex when adding it to the queue.
std::vector<int> bfs(const Graph& g, char start, char end) {
  int s = start - 'A';
  int e = end - 'A';
  // special case, start == end
  if (s == e) {
    return {s};
  }

  std::queue<int> que;
  que.push(s);
  int curr;
  std::vector<bool> visited(g.size(), false);
  std::vector<int> parent(g.size(), -1);
  bool foundEnd = false;
  visited[s] = true;
  while (!que.empty() && !foundEnd) {
    curr = que.front();
    que.pop();

    for (int i = 0; i < static_cast<int>(g[curr].size()); i++) {
      int child = g[curr][i];
      if (!visited[child]) {
        visited[child] = true;
        que.push(child);
        parent[child] = curr;

        if (child == e) {
          foundEnd = true; 
        }
      }
    }
  }

  std::vector<int> onePath;
  if (foundEnd) {
    int curr = e;
    onePath.push_back(curr);
    while (parent[curr] != -1) {
      onePath.push_back(parent[curr]);
      curr = parent[curr];
    }

    std::reverse(onePath.begin(), onePath.end());
  }

  return onePath;
}

void print(const std::vector<int>& onePath) {
  if (onePath.size() != 0) {
    for (int i = 0; i < static_cast<int>(onePath.size()); ++i) {
      std::cout << char('A' + onePath[i]) << ' ';
    }
    std::cout << '\n';
  }
  else {
    std::cout << "no path\n";
  }
}
