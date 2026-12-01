#include <iostream>
#include <algorithm>
using namespace std;

class avl
{
public:
    int h;
    int key;
    avl *left;
    avl *right;

    avl(int k)
    {
        key = k;
        h = 1;
        left = nullptr;
        right = nullptr;
    }
};

int height(avl *n)
{
    return n ? n->h : 0;
}

int balanceheight(avl *n)
{
    return n ? height(n->left) - height(n->right) : 0;
}

void updateheight(avl *n)
{
    n->h = 1 + max(height(n->left), height(n->right));
}

avl *rotateright(avl *y)
{
    avl *x = y->left;
    avl *T2 = x->right;

    x->right = y;
    y->left = T2;

    updateheight(y);
    updateheight(x);
    return x;
}

avl *rotateleft(avl *y)
{
    avl *x = y->right;
    avl *T2 = x->left;

    x->left = y;
    y->right = T2;

    updateheight(y);
    updateheight(x);
    return x;
}

avl *insert(avl *node, int key)
{
    if (node == nullptr)
    {
        return new avl(key);
    }
    else if (key < node->key)
    {
        node->left = insert(node->left, key);
    }
    else if (key > node->key)
    {
        node->right = insert(node->right, key);
    }
    else
    {
        return node;
    }

    updateheight(node);

    int balance = balanceheight(node);

    // LL
    if (balance > 1 && key < node->left->key)
    {
        return rotateright(node);
    }
    // RR
    if (balance < -1 && key > node->right->key)
    {
        return rotateleft(node);
    }
    // LR
    if (balance > 1 && key > node->left->key)
    {
        node->left = rotateleft(node->left);
        return rotateright(node);
    }
    // RL
    if (balance < -1 && key < node->right->key)
    {
        node->right = rotateright(node->right);
        return rotateleft(node);
    }
    return node;
}

avl *getinordersuccesor(avl *root)
{
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

avl *deletenode(avl *root, int key)
{
    if (root == nullptr)
    {
        return root;
    }
    else if (key < root->key)
    {
        root->left = deletenode(root->left, key);
    }
    else if (key > root->key)
    {
        root->right = deletenode(root->right, key);
    }
    else
    {
        // 0 and 1 children case
        if (root->left == nullptr)
        {
            avl *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr)
        {
            avl *temp = root->left;
            delete root;
            return temp;
        }
        // 2 children case
        else
        {
            avl *is = getinordersuccesor(root->right);
            root->key = is->key;
            root->right = deletenode(root->right, is->key);
        }
    }
    updateheight(root);
    int balance = balanceheight(root);

    if (balance > 1 && balanceheight(root->left) >= 0)
    {
        return rotateright(root);
    }
    if (balance < -1 && balanceheight(root->right) <= 0)
    {
        return rotateleft(root);
    }
    if (balance > 1 && balanceheight(root->left) < 0)
    {
        root->left = rotateleft(root->left);
        return rotateright(root);
    }
    if (balance < -1 && balanceheight(root->right) > 0)
    {
        root->right = rotateright(root->right);
        return rotateleft(root);
    }
    return root;
}

bool search(avl *root, int key)
{
    if (root == nullptr)
    {
        return false;
    }
    else if (root->key == key)
    {
        return true;
    }
    else if (root->key < key)
    {
        int val = search(root->right, key);
        return val;
    }
    else
    {
        int val = search(root->left, key);
        return val;
    }
}

avl *minvalue(avl *node)
{
    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

void inorder(avl *root)
{
    if (root == nullptr)
    {
        return;
    }
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main()
{
    avl *root = nullptr;
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30); // RR case
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 25);

    inorder(root); // 10 20 25 30 40 50
    cout << endl;
    root = deletenode(root, 40);
    inorder(root);
}