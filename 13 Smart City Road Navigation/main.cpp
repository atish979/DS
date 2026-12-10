#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

const int INF = numeric_limits<int>::max() / 4;

// Undirected weighted graph: vertices are locations and edges are roads.
class Graph
{
    int n;
    vector<string> names;
    vector<vector<int>> cost;
public:
    Graph(int count) : n(count), names(count), cost(count, vector<int>(count, INF))
    {
        for(int i = 0; i < n; i++) { cout << "Name of location " << i << ": "; cin >> names[i]; cost[i][i] = 0; }
    }
    void addRoad()
    {
        int u, v, w; showLocations();
        cout << "Enter two location indexes and road cost: "; cin >> u >> v >> w;
        if(u < 0 || u >= n || v < 0 || v >= n || w < 0) { cout << "Invalid input.\n"; return; }
        cost[u][v] = cost[v][u] = w;
    }
    void showLocations()
    {
        cout << "Locations: ";
        for(int i = 0; i < n; i++) cout << i << "=" << names[i] << "  ";
        cout << "\n";
    }
    void display()
    {
        for(int i = 0; i < n; i++)
        {
            cout << names[i] << ": ";
            for(int j = 0; j < n; j++) if(cost[i][j] != INF && i != j) cout << names[j] << "(" << cost[i][j] << ") ";
            cout << "\n";
        }
    }
    void bfs(int start)
    {
        if(start < 0 || start >= n) return;
        vector<bool> visited(n, false); queue<int> q;
        visited[start] = true; q.push(start);
        while(!q.empty())
        {
            int u = q.front(); q.pop(); cout << names[u] << " ";
            for(int v = 0; v < n; v++) if(cost[u][v] != INF && !visited[v]) { visited[v] = true; q.push(v); }
        }
        cout << "\n";
    }
    void dfsVisit(int u, vector<bool>& visited)
    {
        visited[u] = true; cout << names[u] << " ";
        for(int v = 0; v < n; v++) if(cost[u][v] != INF && !visited[v]) dfsVisit(v, visited);
    }
    void dfs(int start)
    {
        if(start < 0 || start >= n) return;
        vector<bool> visited(n, false); dfsVisit(start, visited); cout << "\n";
    }
    void dijkstra(int source, int target)
    {
        vector<int> dist(n, INF), parent(n, -1); vector<bool> done(n, false);
        dist[source] = 0;
        for(int step = 0; step < n; step++)
        {
            int u = -1;
            for(int i = 0; i < n; i++) if(!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
            if(u == -1 || dist[u] == INF) break;
            done[u] = true;
            for(int v = 0; v < n; v++) if(cost[u][v] != INF && dist[u] + cost[u][v] < dist[v])
            { dist[v] = dist[u] + cost[u][v]; parent[v] = u; }
        }
        if(dist[target] == INF) { cout << "No route exists.\n"; return; }
        vector<int> path;
        for(int v = target; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        cout << "Shortest route: ";
        for(int v : path) cout << names[v] << (v == target ? "" : " -> ");
        cout << "\nTotal cost: " << dist[target] << "\n";
    }
    void prim()
    {
        vector<int> key(n, INF), parent(n, -1); vector<bool> used(n, false);
        key[0] = 0; int total = 0;
        for(int count = 0; count < n; count++)
        {
            int u = -1;
            for(int i = 0; i < n; i++) if(!used[i] && (u == -1 || key[i] < key[u])) u = i;
            if(u == -1 || key[u] == INF) { cout << "Graph is disconnected; no single spanning tree.\n"; return; }
            used[u] = true; total += key[u];
            if(parent[u] != -1) cout << names[parent[u]] << " - " << names[u] << " : " << key[u] << "\n";
            for(int v = 0; v < n; v++) if(cost[u][v] < key[v] && !used[v]) { key[v] = cost[u][v]; parent[v] = u; }
        }
        cout << "Minimum network cost: " << total << "\n";
    }
};

int main()
{
    int n; cout << "Number of locations: "; cin >> n;
    if(n <= 0) return 0;
    Graph city(n); int choice;
    do
    {
        cout << "\n1.Add road 2.Display roads 3.BFS 4.DFS 5.Shortest route (Dijkstra) 6.Minimum network (Prim) 0.Exit\nChoice: ";
        cin >> choice;
        if(choice == 1) city.addRoad();
        else if(choice == 2) city.display();
        else if(choice >= 3 && choice <= 4)
        {
            int s; city.showLocations(); cout << "Start index: "; cin >> s;
            if(choice == 3) city.bfs(s); else city.dfs(s);
        }
        else if(choice == 5)
        {
            int s, t; city.showLocations(); cout << "Source and destination indexes: "; cin >> s >> t;
            if(s >= 0 && s < n && t >= 0 && t < n) city.dijkstra(s, t);
            else cout << "Invalid indexes.\n";
        }
        else if(choice == 6) city.prim();
    } while(choice != 0);
    return 0;
}
