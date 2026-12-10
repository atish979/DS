#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

const int INF = numeric_limits<int>::max() / 4;

// Airports are vertices; direct flights are weighted undirected edges.
class FlightNetwork
{
    int n;
    vector<string> airport;
    vector<vector<int>> fare;
public:
    FlightNetwork(int count) : n(count), airport(count), fare(count, vector<int>(count, INF))
    {
        for(int i = 0; i < n; i++) { cout << "Airport/city name " << i << ": "; cin >> airport[i]; fare[i][i] = 0; }
    }
    void show()
    {
        for(int i = 0; i < n; i++) cout << i << " = " << airport[i] << "  ";
        cout << "\n";
    }
    void addFlight()
    {
        int a, b, price; show();
        cout << "From index, to index, fare: "; cin >> a >> b >> price;
        if(a < 0 || a >= n || b < 0 || b >= n || price < 0) { cout << "Invalid flight details.\n"; return; }
        fare[a][b] = fare[b][a] = price;
        cout << "Flight connection saved.\n";
    }
    void bfs(int s)
    {
        vector<bool> seen(n, false); queue<int> q; seen[s] = true; q.push(s);
        while(!q.empty())
        {
            int u = q.front(); q.pop(); cout << airport[u] << " ";
            for(int v = 0; v < n; v++) if(fare[u][v] != INF && !seen[v]) { seen[v] = true; q.push(v); }
        }
        cout << "\n";
    }
    void dfsVisit(int u, vector<bool>& seen)
    {
        seen[u] = true; cout << airport[u] << " ";
        for(int v = 0; v < n; v++) if(fare[u][v] != INF && !seen[v]) dfsVisit(v, seen);
    }
    void dfs(int s) { vector<bool> seen(n, false); dfsVisit(s, seen); cout << "\n"; }
    void dijkstra(int s, int t)
    {
        vector<int> d(n, INF), parent(n, -1); vector<bool> done(n, false); d[s] = 0;
        for(int k = 0; k < n; k++)
        {
            int u = -1;
            for(int i = 0; i < n; i++) if(!done[i] && (u == -1 || d[i] < d[u])) u = i;
            if(u == -1 || d[u] == INF) break;
            done[u] = true;
            for(int v = 0; v < n; v++) if(fare[u][v] != INF && d[u] + fare[u][v] < d[v])
            { d[v] = d[u] + fare[u][v]; parent[v] = u; }
        }
        if(d[t] == INF) { cout << "No connected flight route.\n"; return; }
        vector<int> path; for(int v = t; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        for(size_t i = 0; i < path.size(); i++) cout << airport[path[i]] << (i + 1 == path.size() ? "" : " -> ");
        cout << "\nTotal fare: " << d[t] << "\n";
    }
    void prim()
    {
        vector<int> key(n, INF), parent(n, -1); vector<bool> used(n, false); key[0] = 0; int total = 0;
        for(int k = 0; k < n; k++)
        {
            int u = -1;
            for(int i = 0; i < n; i++) if(!used[i] && (u == -1 || key[i] < key[u])) u = i;
            if(u == -1 || key[u] == INF) { cout << "Network is disconnected.\n"; return; }
            used[u] = true; total += key[u];
            if(parent[u] != -1) cout << airport[parent[u]] << " - " << airport[u] << " : " << key[u] << "\n";
            for(int v = 0; v < n; v++) if(!used[v] && fare[u][v] < key[v]) { key[v] = fare[u][v]; parent[v] = u; }
        }
        cout << "Minimum spanning network cost: " << total << "\n";
    }
};

int main()
{
    int n; cout << "Number of airports: "; cin >> n; if(n <= 0) return 0;
    FlightNetwork network(n); int choice;
    do
    {
        cout << "\n1.Add flight 2.BFS connected airports 3.DFS connected airports\n"
             << "4.Shortest route (Dijkstra) 5.Minimum-cost network (Prim) 0.Exit\nChoice: ";
        cin >> choice;
        if(choice == 1) network.addFlight();
        else if(choice == 2 || choice == 3)
        {
            int s; network.show(); cout << "Starting airport index: "; cin >> s;
            if(s < 0 || s >= n) cout << "Invalid index.\n";
            else if(choice == 2) network.bfs(s); else network.dfs(s);
        }
        else if(choice == 4)
        {
            int s, t; network.show(); cout << "Source and destination indexes: "; cin >> s >> t;
            if(s < 0 || s >= n || t < 0 || t >= n) cout << "Invalid indexes.\n";
            else network.dijkstra(s, t);
        }
        else if(choice == 5) network.prim();
    } while(choice != 0);
    return 0;
}
