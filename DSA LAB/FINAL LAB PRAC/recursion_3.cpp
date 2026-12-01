#include <iostream>
#include <algorithm>
using namespace std;

int total = 0;

void solve(int *arr, int n, int start, int sum, int target, int *curr, int size)
{
    if (sum == target)
    {
        total++;
        cout << "Combination " << total << ":";
        for (int i = 0; i < size; i++)
        {
            cout << " " << curr[i];
        }
        cout << endl;
        return;
    }

    for (int i = start; i < n; i++)
    {
        if (sum + arr[i] > target)
        {
            break;
        }

        curr[size] = arr[i];
        solve(arr, n, i + 1, sum + arr[i], target, curr, size + 1);
    }
}

int main()
{
    int n;
    cout << "Number of Vouchers : ";
    cin >> n;
    cout << endl;

    int *arr = new int[n];
    cout << "Voucher Values : ";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int target;
    cout << "Target amount : ";
    cin >> target;

    sort(arr, arr + n);

    int *curr = new int[n];

    solve(arr, n, 0, 0, target, curr, 0);

    if (total == 0)
    {
        cout << "No valid combination exists" << endl;
    }
    else
    {
        cout << "Total Valid Combinations: " << total << endl;
    }

    delete[] arr;
    delete[] curr;
    return 0;
}