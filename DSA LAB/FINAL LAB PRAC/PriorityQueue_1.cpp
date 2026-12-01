#include <iostream>
using namespace std;

class Item
{
public:
    int priority;
    int value;

    Item() : priority(0) , value(0) {}
    Item(int v, int p) :  priority(p) , value(v) {}
};

class heap
{
public:
    Item *arr;
    int size;
    int cap;

    heap(int c)
    {
        cap = c;
        size = 0;
        arr = new Item[cap];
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

    void swapval(Item &a, Item &b)
    {
        Item temp = a;
        a = b;
        b = temp;
    }

    void heapifyup(int i)
    {
        while (i > 0 && arr[parent(i)].priority < arr[i].priority)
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
            if (lc < size && arr[lc].priority > arr[largest].priority)
            {
                largest = lc;
            }
            if (rc < size && arr[rc].priority > arr[largest].priority)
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

    void insert(int n, int p)
    {
        if (isfull())
        {
            cout << "FULL" << endl;
            return ;
        }
        arr[size] = Item(n , p);
        size++;
        heapifyup(size - 1);
    }

    int remove()
    {
        if (isempty())
        {
            cout << "EMPTY" << endl;
            return -1 ;
        }
        int top = arr[0].value;
        arr[0] = arr[size - 1];
        size--;
        heapifydown(0);
        return top;
    }

    int peek()
    {
        if (isempty())
        {
            cout << "Queue is empty!" << endl;
            return -1;
        }
        return arr[0].value;
    }

    void display()
    {
        for (int i = 0; i < size; i++)
            cout << "(" << arr[i].value << ", p" << arr[i].priority << ") ";
        cout << endl;
    }

    ~heap() { delete[] arr; }
};

int main()
{

    heap pq(10);
    pq.insert(10, 2);
    pq.insert(20, 5);
    pq.insert(30, 1);
    pq.insert(50, 3);

    pq.display();                               // (20, p5) (50, p3) (30, p1) (10, p2)
    cout << "Peek: " << pq.peek() << endl;      // 20
    cout << "Removed: " << pq.remove() << endl; // 20
    pq.display();                               // (50, p3) (10, p2) (30, p1)

    while (!pq.isempty())
        cout << pq.remove() << " "; // 50 10 30
    cout << endl;
    return 0;
}