#include <iostream>
using namespace std;

int total = 0;

bool issafe(int **board, int rows, int cols, int n)
{
    // rows check
    for (int i = 0; i < cols; i++)
    {
        if (board[rows][i] == 1)
        {
            return false;
        }
    }

    // cols check
    for (int i = 0; i < rows; i++)
    {
        if (board[i][cols] == 1)
        {
            return false;
        }
    }

    // left diag
    for (int i = rows, j = cols; i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 1)
        {
            return false;
        }
    }

    for (int i = rows, j = cols; i >= 0 && j < n; i--, j++)
    {
        if (board[i][j] == 1)
        {
            return false;
        }
    }
    return true;
}

void printBoard(int **board, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << (board[i][j] == 1 ? "T " : ". ");
        cout << endl;
    }
}

void solve(int **board, int rows, int n)
{
    if (rows == n)
    {
        total++;
        cout << "Arrangement " << total << ":" << endl;
        printBoard(board, n);
        return;
    }

    for (int cols = 0; cols < n; cols++)
    {
        if (issafe(board, rows, cols, n))
        {
            board[rows][cols] = 1;     // choose
            solve(board, rows + 1, n); // explore
            board[rows][cols] = 0;     // un-choose
        }
    }
    return;
}

int main()
{
    int n;
    cin >> n;

    int **board = new int *[n];
    for (int i = 0; i < n; i++)
        board[i] = new int[n]();

    solve(board, 0, n);

    if (total == 0)
        cout << "No valid arrangement exists" << endl;
    else
        cout << "Total Valid Arrangements: " << total << endl;

    for (int i = 0; i < n; i++)
        delete[] board[i];
    delete[] board;
    return 0;
}