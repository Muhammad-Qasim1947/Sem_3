#include <iostream>
#include <string>
using namespace std;

int totalPaths = 0;

bool issafe(int **arr, int x, int y, int n, bool **visited)
{
    if (x >= 0 && y >= 0 && x < n && y < n && arr[x][y] == 1 && !visited[x][y])
    {
        return true;
    }
    return false;
}

void ratinmaze(int **arr, int x, int y, int n, bool **visited, string path)
{
    if (x == n - 1 && y == n - 1)
    {
        totalPaths++;
        cout << "Path : " << totalPaths << " : " << path << endl ;
        return;
    }

    visited[x][y] = true;

    // DOWN
    if (issafe(arr, x + 1, y, n, visited))
    {
        ratinmaze(arr, x + 1, y, n, visited, path + 'D');
    }

    // UP
    if (issafe(arr, x - 1, y, n, visited))
    {
        ratinmaze(arr, x - 1, y, n, visited, path + 'U');
    }

    // RIGHT
    if (issafe(arr, x, y + 1, n, visited))
    {
        ratinmaze(arr, x, y + 1, n, visited, path + 'R');
    }

    // LEFT
    if (issafe(arr, x, y - 1, n, visited))
    {
        ratinmaze(arr, x, y - 1, n, visited, path + 'L');
    }

    visited[x][y] = false;
}

int main()
{
    int n;
    cout << "Enter n : ";
    cin >> n;

    string path;

    int **arr = new int *[n];
    bool **visited = new bool *[n];

    for (int i = 0; i < n; i++)
    {
        arr[i] = new int[n];
        visited[i] = new bool[n];

        for (int j = 0; j < n; j++)
        {
            visited[i][j] = false;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> arr[i][j];
        }
    }

    if (arr[0][0] == 1 && arr[n - 1][n - 1] == 1)
    {
        ratinmaze(arr, 0, 0, n, visited, "");
    }

    if (totalPaths == 0)
    {
        cout << "No safe path exists" << endl;
    }
    else
    {
        cout << "Total Valid paths are : " << totalPaths << endl;
    }

    for (int i = 0; i < n; i++)
    {
        delete[] arr[i];
        delete[] visited[i];
    }
    delete[] arr;
    delete[] visited;

    return 0;
}