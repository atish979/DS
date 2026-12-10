#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

const int INF = numeric_limits<int>::max() / 4;

// Delivery centers are vertices; roads are weighted edges.
class DeliveryGraph
{
    int n;
    vector<string> place;
    vector<vector<int>> weight;
public:
    DeliveryGraph(int count) : n(count), place(count), weight(count, vector<int>(count, INF))
    {
        for(int i = 0; i < n; i++) { cout << "Delivery location " << i << ": "; cin >> place[i]; weight[i][i] = 0; }
    }
    void showPlaces()
    {
        for(int i = 0; i < n; i++) cout << i << "=" << place[i] << "  ";
        cout << "\n";
    }
    void addRoad()
    {
        int u, v, distance; showPlaces();
        cout << "Road endpoints and distance: "; cin >> u >> v >> distance;
        if(u < 0 || u >= n || v < 0 || v >= n || distance < 0) { cout << "Invalid road.\n"; return; }
        weight[u][v] = weight[v][u] = distance;
    }
    void reachable(int start)
    {
        vector<bool> seen(n, false); queue<int> q; seen[start] = true; q.push(start);
        cout << "Reachable locations: ";
        while(!q.empty())
        {
            int u = q.front(); q.pop(); cout << place[u] << " ";
            for(int v = 0; v < n; v++) if(weight[u][v] != INF && !seen[v]) { seen[v] = true; q.push(v); }
        }
        cout << "\n";
    }
    void shortestRoute(int source, int destination)
    {
        vector<int> d(n, INF), parent(n, -1); vector<bool> done(n, false); d[source] = 0;
        for(int k = 0; k < n; k++)
        {
            int u = -1;
            for(int i = 0; i < n; i++) if(!done[i] && (u == -1 || d[i] < d[u])) u = i;
            if(u == -1 || d[u] == INF) break;
            done[u] = true;
            for(int v = 0; v < n; v++) if(weight[u][v] != INF && d[u] + weight[u][v] < d[v])
            { d[v] = d[u] + weight[u][v]; parent[v] = u; }
        }
        if(d[destination] == INF) { cout << "Destination is unreachable.\n"; return; }
        vector<int> path; for(int v = destination; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        cout << "Shortest delivery route: ";
        for(size_t i = 0; i < path.size(); i++) cout << place[path[i]] << (i + 1 == path.size() ? "" : " -> ");
        cout << "\nDistance: " << d[destination] << "\n";
    }
    // Kruskal's algorithm uses a disjoint-set (Union-Find) structure.
    int findRoot(vector<int>& parent, int x)
    {
        if(parent[x] != x) parent[x] = findRoot(parent, parent[x]);
        return parent[x];
    }
    void minimumNetwork()
    {
        struct Edge { int u, v, w; };
        vector<Edge> edges;
        for(int i = 0; i < n; i++)
            for(int j = i + 1; j < n; j++)
                if(weight[i][j] != INF) edges.push_back({i, j, weight[i][j]});
        sort(edges.begin(), edges.end(), [](Edge a, Edge b) { return a.w < b.w; });
        vector<int> parent(n), rank(n, 0);
        for(int i = 0; i < n; i++) parent[i] = i;
        int total = 0, selected = 0;
        for(Edge e : edges)
        {
            int a = findRoot(parent, e.u), b = findRoot(parent, e.v);
            if(a != b)
            {
                if(rank[a] < rank[b]) swap(a, b);
                parent[b] = a;
                if(rank[a] == rank[b]) rank[a]++;
                cout << place[e.u] << " - " << place[e.v] << " : " << e.w << "\n";
                total += e.w; selected++;
            }
        }
        if(selected != n - 1) cout << "The road network is disconnected; a spanning network cannot include every location.\n";
        else cout << "Minimum transportation network cost: " << total << "\n";
    }
};

int main()
{
    int n; cout << "Number of delivery locations: "; cin >> n; if(n <= 0) return 0;
    DeliveryGraph graph(n); int choice;
    do
    {
        cout << "\n1.Add road 2.Show reachable locations 3.Shortest delivery route\n"
             << "4.Minimum-cost transportation network (Kruskal) 0.Exit\nChoice: ";
        cin >> choice;
        if(choice == 1) graph.addRoad();
        else if(choice == 2)
        {
            int s; graph.showPlaces(); cout << "Starting location: "; cin >> s;
            if(s >= 0 && s < n) graph.reachable(s); else cout << "Invalid index.\n";
        }
        else if(choice == 3)
        {
            int s, d; graph.showPlaces(); cout << "Source and destination: "; cin >> s >> d;
            if(s >= 0 && s < n && d >= 0 && d < n) graph.shortestRoute(s, d);
            else cout << "Invalid indexes.\n";
        }
        else if(choice == 4) graph.minimumNetwork();
    } while(choice != 0);
    return 0;
}
