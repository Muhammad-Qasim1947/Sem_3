#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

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
    vector<int> par, rank;
    vector<Edge> e;

    Graph(int v)
    {
        this->v = v;
        for (int i = 0; i < v; i++)
        {
            par.push_back(i);
            rank.push_back(0);
        }
    }

    void addedges(int u, int v, int w)
    {
        e.push_back(Edge(u, v, w));
    }

    int findparent(int x)
    {
        if (par[x] == x)
        {
            return x;
        }
        return par[x] = findparent(par[x]);
    }

    void unionbyrank(int u, int v)
    {
        int parU = findparent(u);
        int parV = findparent(v);

        if (parU == parV)
        {
            return;
        }
        if (rank[parU] > rank[parV])
        {
            par[parV] = parU;
            rank[parU]++;
        }
        else if (rank[parU] < rank[parV])
        {
            par[parV] = parU;
        }
        else
        {
            par[parU] = parV;
        }
    }

    void kruskal()
    {
        sort(e.begin(), e.end());
        int cost = 0;

        for (int i = 0; i < e.size(); i++)
        {
            Edge edge = e[i];

            int parU = findparent(edge.u);
            int parV = findparent(edge.v);
            if (parU != parV)
            {
                unionbyrank(edge.u, edge.v);
                cost += edge.w;
            }
        }
        cout << "MIN COST : " << cost << endl;
    }
};

int main()
{
    Graph g(5);

    g.addedges(0, 1, 10);
    g.addedges(0, 2, 6);
    g.addedges(0, 3, 5);
    g.addedges(1, 3, 15);
    g.addedges(2, 3, 4);

    cout << endl;
    g.kruskal();

    return 0;
}
