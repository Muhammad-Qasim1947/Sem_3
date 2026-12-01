#include <iostream>
using namespace std;

class node
{
public:
    int key;
    node *next;

    node(int k)
    {
        next = nullptr;
        key = k;
    }
};

class chainhashtable
{
public:
    node **table;
    int size;

    int hashFunc(int key) { return key % size; }

    chainhashtable(int s) : size(s)
    {
        table = new node *[size];
        for (int i = 0; i < size; i++)
        {
            table[i] = nullptr;
        }
    }

    ~chainhashtable()
    {
        for (int i = 0; i < size; i++)
        {
            node *curr = table[i];
            while (curr)
            {
                node *temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] table;
    }

    void insert(int key)
    {
        int idx = hashFunc(key);
        node *n = new node(key);
        n->next = table[idx];
        table[idx] = n;
    }

    bool search(int key)
    {
        node *curr = table[hashFunc(key)];
        while (curr)
        {
            if (curr->key == key)
            {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    void remove(int key)
    {
        int idx = hashFunc(key);
        node *curr = table[idx];
        node *prev = nullptr;
        while (curr && curr->key != key)
        {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr)
        {
            cout << key << " not found" << endl;
            return;
        }
        if (prev == nullptr)
        {
            table[idx] = curr->next;
        }
        else
        {
            prev->next = curr->next;
        }
        delete curr;
    }

    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << "[" << i << "] ";
            node *curr = table[i];
            while (curr != NULL)
            {
                cout << curr->key << " -> ";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
    }
};

int main()
{
    chainhashtable ht(7);
    int keys[] = {50, 700, 76, 85, 92, 73, 101};
    for (int i = 0; i < 7; i++)
    ht.insert(keys[i]);
    ht.display();
    cout << ht.search(92) << endl;
    ht.remove(85);
    ht.display();
    return 0;
}