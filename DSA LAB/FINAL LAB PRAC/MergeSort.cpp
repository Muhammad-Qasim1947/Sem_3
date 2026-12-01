#include <iostream>
#include <string>
using namespace std;

class passenger
{
public:
    int id;
    string name;
    int time;
    string tclass;

    passenger()
    {
        id = 0;
        time = 0;
    }

    passenger(int i, string n, int t, string c)
    {
        id = i;
        name = n;
        time = t;
        tclass = c;
    }

    bool comesbefore(const passenger &other) const
    {
        if (time != other.time)
        {
            return time < other.time;
        }
        if (tclass != other.tclass)
        {
            return tclass == "Business";
        }
        return false;
    }

    void display() const
    {
        cout << id << " " << name << " " << time << " " << tclass << endl;
    }

    void merge(passenger *arr, int left, int mid, int right)
    {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        passenger *L = new passenger[n1];
        passenger *R = new passenger[n2];

        for (int i = 0; i < n1; i++)
        {
            L[i] = arr[left + i];
        }
        for (int i = 0; i < n2; i++)
        {
            R[i] = arr[mid + 1 + i];
        }

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {
            if (R[j].comesbefore(L[i]))     // FIX 1: R pehle aaye to R lo
            {
                arr[k] = R[j];
                j++;
            }
            else                            // barabar ho to L (stable)
            {
                arr[k] = L[i];
                i++;
            }
            k++;
        }
        while (i < n1)
        {
            arr[k] = L[i];
            i++;
            k++;
        }
        while (j < n2)
        {
            arr[k] = R[j];
            j++;
            k++;
        }

        delete[] L;                         // FIX 2: memory free
        delete[] R;
    }

    void mergesort(passenger *arr, int left, int right)
    {
        if (left >= right)
        {
            return;
        }
        int mid = left + (right - left) / 2;   // FIX 3: / 2
        mergesort(arr, left, mid);
        mergesort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
};

int main()
{
    int n;
    cout << "Number of Passengers: ";
    cin >> n;

    passenger *p = new passenger[n];
    cout << "ID Name Departure Class" << endl;
    for (int i = 0; i < n; i++)
    {
        cin >> p[i].id >> p[i].name >> p[i].time >> p[i].tclass;
    }

    p[0].mergesort(p, 0, n - 1);    // kisi bhi object ke through call

    cout << "\nSorted Passenger Reservations:" << endl;
    for (int i = 0; i < n; i++)
    {
        p[i].display();
    }

    delete[] p;
    return 0;
}