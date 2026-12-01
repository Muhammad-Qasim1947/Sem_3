#include <iostream>
using namespace std;

int getmin(int *arr, int n)
{
    int min = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }
    return min;
}

int getMax(int arr[], int n)
{
    int mx = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > mx)
        {
            mx = arr[i];
        }
    }
    return mx;
}

void radixsort(int *arr, int n, int exp)
{
    int count[10] = {0};
    int output[50];

    // frequency
    for (int i = 0; i < n; i++)
    {
        count[(arr[i] / exp) % 10]++;
    }

    // commulative count
    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
    }

    for (int i = 0; i < n; i++)
    {
        arr[i] = output[i];
    }
}

void sorting(int *arr, int n)
{
    int max = getMax(arr, n);

    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        radixsort(arr, n, exp);
    }
}

int main()
{
    int n;
    cout << "Number Of Financial Records : " << endl;
    cin >> n;

    int *arr = new int[n];
    cout << "Financial Results : " << endl;
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int loss;
    cout << "Number of largest losses required : ";
    cin >> loss;

    cout << "Original Array : " << endl;
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    cout << "Transformation Offset : " << getmin(arr, n) << endl;

    int min = getmin(arr, n);
    int shift = 0;
    if (min < 0)
    {
        shift = abs(min);
        for (int i = 0; i < n; i++)
        {
            arr[i] += shift;
        }
    }

    cout << "Shifted array: ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    sorting(arr, n);

    cout << "Sorted Transfored Array : ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        arr[i] -= shift;
    }

    cout << "Final Sorted Financial Results : ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    cout << "Largest Profit : " << arr[n-1] << endl;
    cout << "Largest Loss : " << arr[0] << endl;

    cout << "Two Largest Loses : " << arr[0] << " " << arr[1] << endl ;

    delete[] arr;
    return 0;
}