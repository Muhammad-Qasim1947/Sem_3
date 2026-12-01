#include <iostream>
#include <list>
#include <vector>
#include <queue>
using namespace std;

class graph
{
public:
    int v;
    list<int> *l;

    graph()
    {
    }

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

    void printlist(int v)
    {
        for (int i = 0; i < v; i++)
        {
            cout << i << " : ";
            for (int neigh : l[i])
            {
                cout << neigh << " ";
            }
        }
        cout << endl;
    }

    void bfs()
    {
        queue<int> q;
        vector<bool> visit(v, false);

        q.push(0);
        visit[0] = true;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for (int v : l[u])
            {
                if (!visit[v])
                {
                    visit[v] = true;
                    q.push(v);
                }
            }
        }
    }

    void shortest_dist(int src, int dest)
    {
        vector<int> dist(v, -1);
        vector<int> parent(v, -1);
        queue<int> q;

        q.push(src);
        dist[src] = 0;

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int neigh : l[u])
            {
                if (dist[neigh] == -1)
                {
                    dist[neigh] = dist[u] + 1;
                    parent[neigh] = u;
                    q.push(neigh);
                }
            }
        }

        if (dist[dest] == -1)
        {
            cout << "Hospital is unreachable" << endl;
        }

        vector<int> path;
        for (int x = dest; x != -1; x = parent[x])
        {
            path.push_back(x);
        }

        cout << "Shortest Route : ";
        for (int i = path.size() - 1; i >= 0; i--)
        {
            cout << path[i];
            if (i > 0)
            {
                cout << " -> ";
            }
        }

        cout << endl;
        cout << "Minimum Roads Required : " << dist[dest] << endl;
        cout << "Hospital Is Reachable" << endl;
    }
};

int main()
{
    int locations;
    cout << "Locations : ";
    cin >> locations;

    int roads;
    cout << "Roads : ";
    cin >> roads;

    graph g(locations);

    for (int i = 0; i < roads; i++)
    {
        int u = 0, v = 0;
        cin >> u >> v;
        g.addedge(u, v);
    }

    int starting;
    cout << "Starting Locations : ";
    cin >> starting;

    int hospital;
    cout << "Hospital : ";
    cin >> hospital;

    g.bfs();
    cout << endl;
    g.shortest_dist(starting, hospital);
}