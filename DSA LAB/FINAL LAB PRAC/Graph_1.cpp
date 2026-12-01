#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

class graph
{
public:
    int v;
    list<int> *l;

    graph(int v)
    {
        this->v = v;
        l = new list<int>[v];
    }

    void addedge(int u, int v)
    {
        l[u].push_back(v);
        l[v].push_back(u);
    }

    void printlist()
    {
        for (int i = 0; i < v; i++)
        {
            cout << i << " : ";
            for (int neighbour : l[i])
            {
                cout << neighbour << " ";
            }
            cout << endl;
        }
    }

    void bsf()
    {
        queue<int> q;
        vector<int> visited(v, false);

        q.push(0);
        visited[0] = true;

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for (int vis : l[u])
            {
                if (!visited[vis])
                {
                    visited[vis] = true;
                    q.push(vis);
                }
            }
        }
    }

    void dfsHelper(int u, vector<bool> &vis)
    {
        cout << u << " ";
        vis[u] = true;

        for (int v : l[u])
        {
            if (!vis[v])
            {
                dfsHelper(v, vis);
            }
        }
    }

    void dfs()
    {
        int src = 0;
        vector<bool> vis(v, false);

        dfsHelper(src, vis);
    }

    bool dfsCycle(int u, vector<bool> &vis, int par, vector<int> &parent)
    {
        vis[u] = true;
        parent[u] = par;

        for (int v : l[u])
        {
            if (!vis[v])
            {
                if (dfsCycle(v, vis, u, parent))
                {
                    return true;
                }
            }
            else if (v != par)
            {
                vector<int> path;
                int temp = u;

                while (temp != v)
                {
                    path.push_back(temp);
                    temp = parent[temp];
                }
                cout << "Cycle: " << v << " ";

                for (int i = path.size() - 1; i >= 0; i--)
                {
                    cout << path[i] << " ";
                }

                cout << v << endl;
                return true;
            }
        }
        return false;
    }

    bool isCycle()
    {
        vector<bool> vis(v, false);
        vector<int> parent(v, 0);

        for (int i = 0; i < v; i++)
        {
            if (!vis[i])
            {
                if (dfsCycle(i, vis, -1, parent))
                {
                    return true;
                }
            }
        }
        return false;
    }

    void topological()
    {
        vector<int> result;
        vector<int> indegree(v, 0);

        // calculate indegree
        for (int u = 0; u < v; u++) // u -> v
        {
            for (int v : l[u])
            {
                indegree[v]++;
            }
        }

        // push 0 degree vertice into the stack
        queue<int> q;
        for (int i = 0; i < v; i++)
        {
            if (indegree[i] == 0)
            {
                q.push(i);
            }
        }

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            result.push_back(curr);

            for (int v : l[curr])
            {
                indegree[v]--;
                if (indegree[v] == 0)
                {
                    q.push(v);
                }
            }
        }

        if (result.size() != v)
        {
            cout << "Cycle hai, topological sort possible nahi" << endl;
            return;
        }

        for (int i = 0; i < v; i++)
        {
            cout << result[i] << " ";
        }
        cout << endl;
    }
};

class edge
{
public:
    int v;
    int w;

    edge(int vertice, int weight)
    {
        v = vertice;
        w = weight;
    }
};

edge dijkstras(int src, vector<vector<edge>> &e, int v)
{
    vector<int> dist(v, INT_MAX);
    dist[src] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({dist[src], 0});

    while (!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();
        for (edge e : e[u])
        {
            if (dist[e.v] > dist[u] + e.w)
            {
                dist[e.v] = dist[u] + e.w;
                pq.push({dist[e.v], e.v});
            }
        }
    }
    for (int i = 0; i < v; i++)
    {
        cout << dist[i] << " ";
    }
}

int prims(int v, vector<vector<pair<int, int>>> &adj)
{
    vector<bool> inmst(v, false);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});
    int cost = 0;

    while (!pq.empty())
    {
        int weight = pq.top().first;
        int vertice = pq.top().second;
        pq.pop();

        if (!inmst[vertice])
        {
            inmst[vertice] = true;
            cost += weight;

            for (int i = 0; i < adj[vertice].size(); i++)
            {
                int v = adj[vertice][i].first;
                int w = adj[vertice][i].second;
                pq.push({w, v});
            }
        }
    }
    return cost;
}

class Edge
{
public:
    int u, v, w;

    Edge(int u, int v, int w)
    {
        this->u = u;
        this->v = v;
        this->w = w;
    }

    bool operator<(const Edge &other) const
    {
        return this->w < other.w;
    }
};

class Graph
{
public:
    int v;
    vector<Edge> edges;
    vector<int> rank, parent;

    Graph(int v)
    {
        this->v = v;
        for (int i = 0; i < v; i++)
        {
            parent.push_back(i);
            rank.push_back(0);
        }
    }

    void addEdge(int u, int v, int w)
    {
        edges.push_back(Edge(u, v, w));
    }

    int find(int x)
    {
        if (parent[x] == x)
        {
            return x;
        }
        return parent[x] = find(parent[x]);
    }

    void unionbyrank(int u, int v)
    {
        int parU = find(u);
        int parV = find(v);

        if (parU == parV)
        {
            return;
        }
        if (rank[parU] == rank[parV])
        {
            parent[parV] = parU;
            rank[parU]++;
        }
        else if (rank[parU] > rank[parV])
        {
            parent[parV] = parU;
        }
        else
        {
            parent[parU] = parV;
        }
    }

    void kruskal()
    {
        sort(edges.begin(), edges.end());
        int mstcost = 0;

        for (int i = 0; i < edges.size(); i++)
        {
            Edge e = edges[i];

            int parU = find(e.u);
            int parV = find(e.v);
            if (parU != parV)
            {
                unionbyrank(parU, parV);
                mstcost += e.w;
            }
        }
        cout << "MST COST : " << mstcost << endl;
    }
};

int main()
{
    graph g(6);

    g.addedge(3, 1);
    g.addedge(2, 3);
    g.addedge(4, 0);
    g.addedge(4, 1);
    g.addedge(5, 0);
    g.addedge(5, 2);
    g.printlist();

    cout << "bfs : ";
    g.bsf();

    cout << endl;

    cout << "dfs : ";
    g.dfs();

    cout << endl;
    cout << g.isCycle();

    cout << endl;
    g.topological();

    // DIJKASTRA
    int v = 6;
    vector<vector<edge>> e(v);

    e[0].push_back(edge(1, 2));
    e[0].push_back(edge(2, 4));

    e[1].push_back(edge(2, 1));
    e[1].push_back(edge(3, 7));

    e[2].push_back(edge(4, 3));

    e[3].push_back(edge(5, 1));

    e[4].push_back(edge(3, 2));
    e[4].push_back(edge(5, 5));

    cout << "dijkstras : ";
    dijkstras(0, e, 6);

    int V = 4;
    vector<vector<pair<int, int>>> adj(V);

    adj[0].push_back({1, 10}); // v, wt
    adj[1].push_back({0, 10}); // u, wt

    adj[0].push_back({3, 30});
    adj[3].push_back({0, 30});

    adj[0].push_back({2, 15});
    adj[2].push_back({0, 15});

    cout << endl;
    cout << "prims : " << prims(V, adj);

    Graph graph(4);

    graph.addEdge(0, 1, 10);
    graph.addEdge(0, 2, 6);
    graph.addEdge(0, 3, 5);
    graph.addEdge(1, 3, 15);
    graph.addEdge(2, 3, 4);

    cout << endl;
    graph.kruskal();

    return 0;
}