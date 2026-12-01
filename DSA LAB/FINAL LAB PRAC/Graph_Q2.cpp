#include <iostream>
#include <list>
#include <queue>
#include <vector>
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

    void dfsHelper(int u, vector<bool> &vis, int &count)
    {
        cout << u << " ";
        vis[u] = true;
        count++;

        for (int v : l[u])
        {
            if (!vis[v])
            {
                dfsHelper(v, vis, count);
            }
        }
    }

    void dfs()
    {
        vector<bool> vis(v, false);

        int totalzones = 0;
        int largestzone = 0;
        int largestsize = 0;

        for (int i = 0; i < v; i++)
        {
            if (!vis[i])
            {
                totalzones++;
                int count = 0;

                cout << "Communication Zone " << totalzones << " : ";
                dfsHelper(i, vis, count);
                cout << endl;

                if (count > largestsize)
                {
                    largestsize = count;
                    largestzone = totalzones;
                }
            }
        }
        cout << "Total communication zones : " << totalzones << endl;
        cout << "Largest Zone: Zone " << largestzone << endl;
        cout << "Largest Zone Size: " << largestsize << " cities" << endl;

        cout << "Isolated Cities : " << endl;

        bool found = false;

        for (int i = 0; i < v; i++)
        {
            if (l[i].empty())
            {
                cout << i << " ";
                found = true;
            }
        }

        if (!found)
        {
            cout << "None";
        }
        cout << endl;
    }
};

int main()
{
    int cities;
    cout << "Cities : ";
    cin >> cities;

    int links;
    cout << "Communication Links : ";
    cin >> links;

    graph g(cities);

    for (int i = 0; i < links; i++)
    {
        int u = 0, v = 0;
        cin >> u >> v;
        g.addedge(u, v);
    }

    g.dfs();
}