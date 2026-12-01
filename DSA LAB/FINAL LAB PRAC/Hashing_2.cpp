#include <iostream>
#include <string>
using namespace std;

class openhashtable
{
    int *keys;
    string *state;
    int mode;
    int size;
    int count;

public:
    int hash1(int key)
    {
        return key % size;
    }
    int hash2(int key)
    {
        return 7 - (size % 7);
    }

    int probe(int key, int i)
    {
        if (mode == 1)
        {
            return (hash1(key) + i) % size;
        }
        else
        {
            return (hash1(key) + i * i) % size;
        }
        return (hash1(key) + i * hash2(key)) % size;
    }

    bool isprime(int n)
    {
        if (n < 2)
        {
            return false;
        }
        for (int i = 2; i * i < n; i++)
        {
            if (n % i == 0)
            {
                return false;
            }
        }
        return true;
    }

    int nextprime(int n)
    {
        while (!isprime(n))
        {
            n++;
        }
        return n;
    }

    void init()
    {
        keys = new int[size];
        state = new string[size];
        for (int i = 0; i < size; i++)
        {
            state[i] = "EMPTY";
        }
        count = 0;
    }

    openhashtable(int s, int m) : size(s), mode(m) { init(); }

    ~openhashtable()
    {
        delete[] keys;
        delete[] state;
    }

    double loadFactor() { return (double)count / size; }

    // rehashing
    void rehash()
    {
        int oldsize = size;
        int *oldkeys = keys;
        string *oldstate = state;

        size = nextprime(2 * oldsize);
        init();

        for (int i = 0; i < size; i++)
        {
            if (oldstate[i] == "OCCUPIED")
            {
                insert(oldkeys[i]);
            }
        }
        delete[] oldkeys;
        delete[] oldstate;
    }

    bool insert(int key)
    {
        if (loadFactor() > 0.70)
        {
            rehash();
        }
        for (int i = 0; i < size; i++)
        {
            int idx = probe(key, i);
            if (state[idx] != "OCCUPIED")
            {
                keys[idx] = key;
                state[idx] = "OCCUPIED";
                count++;
                return true;
            }
        }
        cout << "Could not insert " << key << endl;
        return false;
    }

    int search(int key)
    {
        for (int i = 0; i < size; i++)
        {
            int idx = probe(key, i);
            if (keys[idx] == key && state[idx] == "OCCUPIED")
            {
                cout << "FOUND" << endl;
                return idx;
            }
            if (state[idx] == "EMPTY")
            {
                cout << "NOT FOUND" << endl;
                return -1;
            }
        }
        return -1;
    }

    void remove(int key)
    {
        int idx = search(key);
        if (idx == -1)
        {
            cout << "NOT FOUND" << endl;
        }
        state[idx] = "DELETED";
        count--;
    }

    void display()
    {
        for (int i = 0; i < size; i++)
        {
            if (state[i] == "OCCUPIED")
            {
                cout << keys[i] << " ";
            }
            else if (state[i] == "DELETED")
            {
                cout << "DELETED";
            }
            else
            {
                cout << "EMPTY ";
            }
        }
    }
};

int main()
{
    openhashtable ht(7, 1);
    int keys[] = {50, 700, 76, 85, 92};
    for (int i = 0; i < 5; i++)
        ht.insert(keys[i]);
    ht.display();
    cout << "Index of 92: " << ht.search(92) << endl;
    return 0;
}