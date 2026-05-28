#pragma once
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class CityGraph {
private:
  unordered_map<string, vector<pair<string, int>>> adjList;

public:
  void addEdge(const string &u, const string &v, int distance) {
    adjList[u].push_back({v, distance});
    adjList[v].push_back({u, distance});
  }

  int shortestPath(const string &src, const string &dest,
                   vector<string> &pathOut) {
    unordered_map<string, int> dist;
    unordered_map<string, string> parent;
    for (auto &p : adjList) {
      dist[p.first] = numeric_limits<int>::max();
    }
    priority_queue<pair<int, string>, vector<pair<int, string>>,
                   greater<pair<int, string>>>
        pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
      int d = pq.top().first;
      string u = pq.top().second;
      pq.pop();
      if (u == dest)
        break;
      if (d > dist[u])
        continue;
      for (auto &edge : adjList[u]) {
        string v = edge.first;
        int w = edge.second;
        if (dist[u] + w < dist[v]) {
          dist[v] = dist[u] + w;
          parent[v] = u;
          pq.push({dist[v], v});
        }
      }
    }
    if (dist.find(dest) == dist.end() ||
        dist[dest] == numeric_limits<int>::max())
      return -1;
    string curr = dest;
    vector<string> temp;
    while (curr != src) {
      temp.push_back(curr);
      curr = parent[curr];
    }
    temp.push_back(src);
    for (int i = temp.size() - 1; i >= 0; i--)
      pathOut.push_back(temp[i]);
    return dist[dest];
  }

  vector<string> getCities() {
    vector<string> cities;
    for (auto &p : adjList)
      cities.push_back(p.first);
    return cities;
  }

  // Get all edges for drawing
  vector<tuple<string, string, int>> getEdges() {
    vector<tuple<string, string, int>> edges;
    for (auto &p : adjList) {
      for (auto &e : p.second) {
        if (p.first < e.first) // avoid duplicates
          edges.push_back(make_tuple(p.first, e.first, e.second));
      }
    }
    return edges;
  }

  int getEdgeDistance(const string &a, const string &b) {
    for (auto &e : adjList[a]) {
      if (e.first == b)
        return e.second;
    }
    return -1;
  }
};
