#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// avl tree
struct AVLNode
{
    int key, height;
    AVLNode *left, *right;
    AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(AVLNode* n)
{
    return n ? n->height : 0;
}

void update(AVLNode* n)
{
    if (n)
        n->height = 1 + max(height(n->left), height(n->right));
}

AVLNode* rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

AVLNode* rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

AVLNode* insertAVL(AVLNode* n, int key)
{
    if (!n)
        return new AVLNode(key);

    if (key < n->key)
        n->left = insertAVL(n->left, key);
    else if (key > n->key)
        n->right = insertAVL(n->right, key);
    else
        return n;

    update(n);
    int balance = height(n->left) - height(n->right);

    if (balance > 1 && key < n->left->key)
        return rotateRight(n);

    if (balance < -1 && key > n->right->key)
        return rotateLeft(n);

    if (balance > 1 && key > n->left->key)
    {
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }

    if (balance < -1 && key < n->right->key)
    {
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }

    return n;
}

void preorderAVL(AVLNode* n)
{
    if (!n)
        return;
    cout << n->key << " ";
    preorderAVL(n->left);
    preorderAVL(n->right);
}

// 2-3 tree
struct T23Node
{
    int n, k[2];
    T23Node* c[3];
    T23Node()
    {
        n = 0;
        k[0] = k[1] = 0;
        c[0] = c[1] = c[2] = nullptr;
    }
};

struct Split
{
    bool up = false;
    int key = 0;
    T23Node* right = nullptr;
};

void addKey(T23Node* t, int key, T23Node* right)
{
    if (key < t->k[0])
    {
        t->k[1] = t->k[0];
        t->k[0] = key;
        t->c[2] = t->c[1];
        t->c[1] = right;
    }
    else
    {
        t->k[1] = key;
        t->c[2] = right;
    }
    t->n = 2;
}

Split insertT23Rec(T23Node* t, int x)
{
    if (!t)
    {
        Split s;
        s.up = true;
        s.key = x;
        return s;
    }

    if (!t->c[0])
    {
        if (t->n == 0)
        {
            t->k[0] = x;
            t->n = 1;
            return {};
        }
        if (t->n == 1)
        {
            addKey(t, x, nullptr);
            return {};
        }
        int a = t->k[0];
        int b = t->k[1];
        int lo = min(a, min(b, x));
        int hi = max(a, max(b, x));
        int mid = a + b + x - lo - hi;
        t->k[0] = lo;
        t->n = 1;
        T23Node* right = new T23Node();
        right->k[0] = hi;
        right->n = 1;
        return {true, mid, right};
    }

    int pos = (t->n == 1) ? (x < t->k[0] ? 0 : 1)
                          : (x < t->k[0] ? 0 : (x < t->k[1] ? 1 : 2));

    Split s = insertT23Rec(t->c[pos], x);
    if (!s.up)
        return {};

    if (t->n == 1)
    {
        addKey(t, s.key, s.right);
        return {};
    }

    T23Node* left = t;
    T23Node* right = new T23Node();
    int upKey;
    if (pos == 0)
    {
        upKey = t->k[0];
        left->k[0] = s.key;
        right->k[0] = t->k[1];
    }
    else if (pos == 1)
    {
        upKey = s.key;
        left->k[0] = t->k[0];
        right->k[0] = t->k[1];
    }
    else
    {
        upKey = t->k[1];
        left->k[0] = t->k[0];
        right->k[0] = s.key;
    }
    left->n = right->n = 1;
    return {true, upKey, right};
}

T23Node* insertT23(T23Node* root, int x)
{
    Split s = insertT23Rec(root, x);
    if (s.up)
    {
        T23Node* newRoot = new T23Node();
        newRoot->k[0] = s.key;
        newRoot->n = 1;
        newRoot->c[0] = root;
        newRoot->c[1] = s.right;
        return newRoot;
    }
    return root;
}

void preorderT23(T23Node* t)
{
    if (!t)
        return;
    cout << t->k[0] << " ";
    if (t->n == 2)
        cout << t->k[1] << " ";
    for (int i = 0; i <= t->n; i++)
        preorderT23(t->c[i]);
}


int main()
{
    vector<int> values = {10, 5, 4, 3, 1, 2, 6, 7, 9, 8};
    
    // avl tree
    AVLNode* avlRoot = nullptr;
    for (int v : values)
        avlRoot = insertAVL(avlRoot, v);

    cout << "AVL : ";
    preorderAVL(avlRoot);
    cout << "\n";

    // 2-3 tree
    T23Node* t23Root = nullptr;
    for (int v : values)
        t23Root = insertT23(t23Root, v);

    cout << "2-3 : ";
    preorderT23(t23Root);
    cout << "\n";

    // heap list
    vector<int> heap = {1, 5, 4, 3, 10, 2, 6, 7, 9, 8, 11};
    make_heap(heap.begin(), heap.end());
    cout << "Heap after build: ";
    for (int x : heap)
        cout << x << " ";
    cout << "\n";

    heap.push_back(12);
    push_heap(heap.begin(), heap.end());
    cout << "Heap after inserting 12: ";
    for (int x : heap)
        cout << x << " ";
    cout << "\n";

    sort_heap(heap.begin(), heap.end());
    cout << "Sorted array using heapsort: ";
    for (int x : heap)
        cout << x << " ";
    cout << "\n";

    return 0;
}

