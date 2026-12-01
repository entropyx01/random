
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

#define T 2

// ============ AVL TREE ============

struct AVLNode
{
    int key, height;
    AVLNode *left, *right;

    AVLNode(int value)
    {
        key = value;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(AVLNode *node)
{
    return node ? node->height : 0;
}

void updateHeight(AVLNode *node)
{
    node->height = 1 + max(getHeight(node->left),
                          getHeight(node->right));
}

int getBalanceFactor(AVLNode *node)
{
    return getHeight(node->left) - getHeight(node->right);
}

AVLNode *rotateRight(AVLNode *node)
{
    AVLNode *newRoot = node->left;
    node->left = newRoot->right;
    newRoot->right = node;

    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

AVLNode *rotateLeft(AVLNode *node)
{
    AVLNode *newRoot = node->right;
    node->right = newRoot->left;
    newRoot->left = node;

    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

AVLNode *balanceAVLTree(AVLNode *node)
{
    if (!node) return NULL;

    updateHeight(node);
    int balance = getBalanceFactor(node);

    if (balance > 1)
    {
        if (getBalanceFactor(node->left) < 0)
            node->left = rotateLeft(node->left);

        return rotateRight(node);
    }

    if (balance < -1)
    {
        if (getBalanceFactor(node->right) > 0)
            node->right = rotateRight(node->right);

        return rotateLeft(node);
    }

    return node;
}

AVLNode *insertAVL(AVLNode *node, int value)
{
    if (!node) return new AVLNode(value);

    if (value < node->key)
        node->left = insertAVL(node->left, value);
    else if (value > node->key)
        node->right = insertAVL(node->right, value);
    else
        return node;

    return balanceAVLTree(node);
}

AVLNode *deleteAVL(AVLNode *node, int value)
{
    if (!node) return NULL;

    if (value < node->key)
        node->left = deleteAVL(node->left, value);
    else if (value > node->key)
        node->right = deleteAVL(node->right, value);
    else
    {
        if (!node->left || !node->right)
        {
            AVLNode *child = node->left ? node->left : node->right;
            delete node;
            return child;
        }

        AVLNode *successor = node->right;

        while (successor->left)
            successor = successor->left;

        node->key = successor->key;
        node->right = deleteAVL(node->right, successor->key);
    }

    return balanceAVLTree(node);
}

void displayAVL(AVLNode *node)
{
    if (!node) return;

    displayAVL(node->left);
    cout << node->key << " ";
    displayAVL(node->right);
}

void freeAVLTree(AVLNode *node)
{
    if (!node) return;

    freeAVLTree(node->left);
    freeAVLTree(node->right);
    delete node;
}


// ============ B-TREE ============

struct BTreeNode
{
    vector<int> keys;
    vector<BTreeNode*> children;
    bool isLeaf;

    BTreeNode(bool leaf)
    {
        isLeaf = leaf;
    }
};

class BTree
{
    BTreeNode *root;

    bool searchKey(BTreeNode *node, int value)
    {
        if (!node) return false;

        int i = lower_bound(node->keys.begin(),
                            node->keys.end(), value)
                            - node->keys.begin();

        if (i < node->keys.size() && node->keys[i] == value)
            return true;

        if (node->isLeaf)
            return false;

        return searchKey(node->children[i], value);
    }

    void splitChild(BTreeNode *parent, int index)
    {
        BTreeNode *leftNode = parent->children[index];
        BTreeNode *rightNode = new BTreeNode(leftNode->isLeaf);

        int middleKey = leftNode->keys[T-1];

        rightNode->keys.assign(leftNode->keys.begin()+T,
                               leftNode->keys.end());

        leftNode->keys.resize(T-1);

        if (!leftNode->isLeaf)
        {
            rightNode->children.assign(
                leftNode->children.begin()+T,
                leftNode->children.end());

            leftNode->children.resize(T);
        }

        parent->children.insert(
            parent->children.begin()+index+1, rightNode);

        parent->keys.insert(
            parent->keys.begin()+index, middleKey);
    }

    void insertIntoNonFullNode(BTreeNode *node, int value)
    {
        int i = node->keys.size()-1;

        if (node->isLeaf)
        {
            node->keys.insert(
                lower_bound(node->keys.begin(),
                            node->keys.end(), value), value);
        }
        else
        {
            while (i >= 0 && value < node->keys[i])
                i--;

            i++;

            if (node->children[i]->keys.size() == 2*T-1)
            {
                splitChild(node, i);

                if (value > node->keys[i])
                    i++;
            }

            insertIntoNonFullNode(node->children[i], value);
        }
    }

    void displayBTree(BTreeNode *node)
    {
        if (!node) return;

        int i;

        for (i = 0; i < node->keys.size(); i++)
        {
            if (!node->isLeaf)
                displayBTree(node->children[i]);

            cout << node->keys[i] << " ";
        }

        if (!node->isLeaf)
            displayBTree(node->children[i]);
    }

    void freeBTree(BTreeNode *node)
    {
        if (!node) return;

        for (int i = 0; i < node->children.size(); i++)
            freeBTree(node->children[i]);

        delete node;
    }

public:

    BTree()
    {
        root = NULL;
    }

    void insert(int value)
    {
        if (searchKey(root, value))
            return;

        if (!root)
            root = new BTreeNode(true);

        if (root->keys.size() == 2*T-1)
        {
            BTreeNode *newRoot = new BTreeNode(false);

            newRoot->children.push_back(root);
            splitChild(newRoot, 0);

            root = newRoot;
        }

        insertIntoNonFullNode(root, value);
    }

    void search(int value)
    {
        if (searchKey(root, value))
            cout << "Key found";
        else
            cout << "Key not found";
    }

    void display()
    {
        displayBTree(root);
    }

    ~BTree()
    {
        freeBTree(root);
    }
};


// ============ MAIN FUNCTION ============

int main()
{
    AVLNode *avlRoot = NULL;
    BTree btree;

    int choice, value;

    do
    {
        cout << "\n\n--- AVL TREE AND B-TREE ---";
        cout << "\n1. AVL Insert";
        cout << "\n2. AVL Delete";
        cout << "\n3. B-Tree Insert";
        cout << "\n4. B-Tree Search";
        cout << "\n5. Display AVL";
        cout << "\n6. Display B-Tree";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";

        cin >> choice;

        if (choice >= 1 && choice <= 4)
        {
            cout << "Enter value: ";
            cin >> value;
        }

        if (choice == 1)
            avlRoot = insertAVL(avlRoot, value);

        else if (choice == 2)
            avlRoot = deleteAVL(avlRoot, value);

        else if (choice == 3)
            btree.insert(value);

        else if (choice == 4)
            btree.search(value);

        else if (choice == 5)
        {
            cout << "AVL Tree: ";
            displayAVL(avlRoot);
        }

        else if (choice == 6)
        {
            cout << "B-Tree: ";
            btree.display();
        }

        else if (choice != 0)
            cout << "Invalid choice!";

    } while (choice != 0);

    freeAVLTree(avlRoot);

    return 0;
}
