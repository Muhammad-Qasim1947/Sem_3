#include <iostream>
using namespace std;

bool issafe(int **board, int x, int y, int n, char ch)
{
    if (x < 0 && y < 0 && x >= 0 && y >= 0 && board[x][y] == '#' && board[x][y] != ch)
    {
        return false;
    }
    return true;
}

bool wordsearch(int **board, int x, int y, int n, string word, int index)
{
    if (index == word.length())
    {
        return true;
    }
    if (issafe(board, x, y, n, word[index]))
    {
        char temp = board[x][y];
        board[x][y] = '#';

        // Down
        if (wordsearch(board, x + 1, y, n, word, index + 1))
            return true;

        // Up
        if (wordsearch(board, x - 1, y, n, word, index + 1))
            return true;

        // Right
        if (wordsearch(board, x, y + 1, n, word, index + 1))
            return true;

        // Left
        if (wordsearch(board, x, y - 1, n, word, index + 1))
            return true;

        // Back Tracking
        board[x][y] = temp;
    }
    return false ;
}

int main()
{
}