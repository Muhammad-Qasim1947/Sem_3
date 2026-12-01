#include <iostream>
using namespace std;

class heap
{
public:
    int *arr;
    int cap;
    int size;

    heap(int c)
    {
        cap = c;
        size = 0;
        arr = new int[cap];
    }

    int parent(int i)
    {
        return (i - 1) / 2;
    }
    int leftchild(int i)
    {
        return 2 * i + 1;
    }
    int rightchild(int i)
    {
        return 2 * i + 2;
    }

    void swapval(int &a, int &b)
    {
        int temp = a;
        a = b;
        b = temp;
    }

    void heapifyup(int i)
    {
        while (i > 0 && arr[parent(i)] < arr[i])
        {
            swapval(arr[parent(i)], arr[i]);
            i = parent(i);
        }
    }

    void heapifydown(int i)
    {
        while (true)
        {
            int largest = i;
            int lc = leftchild(i);
            int rc = rightchild(i);
            if (lc < size && arr[lc] > arr[largest])
            {
                largest = lc;
            }
            if (rc < size && arr[rc] > arr[largest])
            {
                largest = rc;
            }
            if (largest == i)
            {
                break;
            }
            swapval(arr[i], arr[largest]);
            i = largest;
        }
    }

    bool isfull()
    {
        return size == cap;
    }

    bool isempty()
    {
        return size == 0;
    }

    void insert(int n)
    {
        if (isfull())
        {
            cout << "Full" << endl;
            return;
        }
        arr[size] = n;
        size++;
        heapifyup(size - 1);
    }

    int deletemax()
    {
        if (isempty())
        {
            cout << "Empty" << endl;
            return -1;
        }
        int top = arr[0];
        arr[0] = arr[size - 1];
        size--;
        heapifydown(0);
        return top;
    }

    void buildheap(int *a, int n)
    {
        if (n > cap)
        {
            cout << "ERROR" << endl;
            return;
        }
        for (int i = 0; i < n; i++)
        {
            arr[i] = a[i];
        }
        size = n;
        for (int i = n / 2 - 1; i >= 0; i--)
        {
            heapifydown(i);
        }
    }

    int peek()
    {
        if (isempty())
        {
            cout << "Heap is empty!" << endl;
            return -1;
        }
        return arr[0];
    }

    void display()
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    void heapsort(int a[], int n)
    {
        buildheap(a, n);
        while (size > 1)
        {
            swap(arr[0], arr[size - 1]);
            size--;
            heapifydown(0);
        }
        for (int i = 0; i < n; i++)
        {
            a[i] = arr[i];
        }
    }

    ~heap() { delete[] arr; }
};

int main()
{
    heap h(10);
    int values[] = {20, 15, 30, 10, 40};
    for (int i = 0; i < 5; i++)
        h.insert(values[i]);
    h.display();                                  // 40 30 20 10 15
    cout << "Peek: " << h.peek() << endl;         // 40
    cout << "Deleted: " << h.deletemax() << endl; // 40
    h.display();                                  // 30 15 20 10
    heap h2(10);
    int a[] = {4, 10, 3, 5, 1};
    h2.buildheap(a, 5);
    h2.display(); // 10 5 3 4 1

    h2.heapsort(a, 5);

    for (int i = 0; i < 5; i++)
        cout << a[i] << " "; // 10 15 20 30 40
    cout << endl;
    return 0;
}