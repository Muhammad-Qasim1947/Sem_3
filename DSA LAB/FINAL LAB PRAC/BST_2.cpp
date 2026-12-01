#include <iostream>
#include <queue>
using namespace std;

class node
{
public:
    int data;
    node *left;
    node *right;

    node(int n)
    {
        left = right = NULL;
        data = n;
    }
};

node *insert(node *root, int key)
{
    if (root == nullptr)
    {
        return new node(key);
    }
    else if (root->data < key)
    {
        root->right = insert(root->right, key);
    }
    else
    {
        root->left = insert(root->left, key);
    }
    return root;
}

bool search(node *root, int key)
{
    if (root == nullptr)
    {
        return false;
    }
    else if (root->data < key)
    {
        return search(root->right, key);
    }
    else if (root->data > key)
    {
        return search(root->left, key);
    }
    else
    {
        return true;
    }
}

void inorder(node *root)
{
    if (root == NULL)
    {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(node *root)
{
    if (root == NULL)
    {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void preorder(node *root)
{
    if (root == NULL)
    {
        return;
    }
    cout << root->data;
    preorder(root->left);
    preorder(root->right);
}

void levelorder(node *root)
{
}

node *getinordersuccessor(node *root) // left most node in right subtree
{
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

node *delete_node(node *root, int key)
{
    if (root == NULL)
    {
        return NULL;
    }
    if (root->data > key)
    {
        root->left = delete_node(root->left, key);
    }
    else if (root->data < key)
    {
        root->right = delete_node(root->right, key);
    }
    else
    {
        // 0 and 1 children case
        if (root->left == NULL)
        {
            node *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            node *temp = root->left;
            delete root;
            return temp;
        }
        // 2 children case
        else
        {
            node *Is = getinordersuccessor(root->right);
            root->data = Is->data;
            root->right = delete_node(root->right, Is->data);
        }
    }
    return root;
}

int height(node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    int leftheight = height(root->left);
    int rightheight = height(root->right);
    if (leftheight > rightheight)
    {
        return 1 + leftheight;
    }
    else
    {
        return 1 + rightheight;
    }
}

int height_of_node(node *root, int key)
{
    if (root == NULL)
    {
        return 0;
    }
    if (root->data == key)
    {
        return height(root);
    }
    else if (root->data < key)
    {
        return height_of_node(root->right, key);
    }
    else
    {
        return height_of_node(root->left, key);
    }
}

int findmin(node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    while (root->left != nullptr)
    {
        root = root->left;
    }
    return root->data;
}

int findmax(node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    while (root->right != nullptr)
    {
        root = root->right;
    }
    return root->data;
}

int count_nodes(node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    int leftcount = count_nodes(root->left);
    int rightcount = count_nodes(root->right);
    return leftcount + rightcount + 1;
}

int sumofnodes(node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    int leftnodes = sumofnodes(root->left);
    int rightnodes = sumofnodes(root->right);

    return leftnodes + rightnodes + root->data;
}

void printleaves(node *root)
{
    if (root == NULL)
    {
        return;
    }

    if (root->left == nullptr && root->right == nullptr)
    {
        cout << root->data;
    }
    printleaves(root->left);
    printleaves(root->right);
}

void printinternalnodes(node *root)
{
    if (root == NULL)
    {
        return;
    }

    if (root->left != nullptr || root->right != nullptr)
    {
        cout << root->data;
    }
    printinternalnodes(root->left);
    printinternalnodes(root->right);
}

int countleaves(node *root)
{
    if (root == nullptr)
    {
        return;
    }

    if (root->left == nullptr && root->right == nullptr)
    {
        return 1;
    }
    return countleaves(root->left) + countleaves(root->right);
}

int countinternalnodes(node *root)
{
    if (root == nullptr)
    {
        return;
    }
    if (root->left == NULL && root->right == NULL)
    {
        return 0;
    }
    return countinternalnodes(root->left) + countleaves(root->right) + 1;
}

void levelorder(node *root)
{
    if (root == NULL)
    {
        return;
    }

    queue<node *> q;
    q.push(root);
    while (!q.empty())
    {
        node *curr = q.front();
        q.pop();
        cout << curr->data;
        if (curr->left != NULL)
        {
            q.push(curr->left);
        }
        if (curr->right != NULL)
        {
            q.push(curr->right);
        }
    }
}

int main()
{
}