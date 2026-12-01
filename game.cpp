
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

#define T 2

// -------- AVL TREE --------

struct ANode
{
    int key,height;
    ANode *left,*right;

    ANode(int x)
    {
        key=x;height=1;
        left=right=NULL;
    }
};

int h(ANode *p){return p?p->height:0;}

void update(ANode *p)
{
    p->height=1+max(h(p->left),h(p->right));
}

ANode *rightRotate(ANode *p)
{
    ANode *q=p->left;
    p->left=q->right;
    q->right=p;
    update(p);update(q);
    return q;
}

ANode *leftRotate(ANode *p)
{
    ANode *q=p->right;
    p->right=q->left;
    q->left=p;
    update(p);update(q);
    return q;
}

ANode *balance(ANode *p)
{
    if(!p)return NULL;
    update(p);
    int b=h(p->left)-h(p->right);

    if(b>1)
    {
        if(h(p->left->right)>h(p->left->left))
            p->left=leftRotate(p->left);
        return rightRotate(p);
    }

    if(b<-1)
    {
        if(h(p->right->left)>h(p->right->right))
            p->right=rightRotate(p->right);
        return leftRotate(p);
    }

    return p;
}

ANode *insertAVL(ANode *p,int x)
{
    if(!p)return new ANode(x);

    if(x<p->key)p->left=insertAVL(p->left,x);
    else if(x>p->key)p->right=insertAVL(p->right,x);
    else return p;

    return balance(p);
}

ANode *deleteAVL(ANode *p,int x)
{
    if(!p)return NULL;

    if(x<p->key)p->left=deleteAVL(p->left,x);
    else if(x>p->key)p->right=deleteAVL(p->right,x);
    else
    {
        if(!p->left||!p->right)
        {
            ANode *q=p->left?p->left:p->right;
            delete p;
            return q;
        }

        ANode *q=p->right;
        while(q->left)q=q->left;

        p->key=q->key;
        p->right=deleteAVL(p->right,q->key);
    }

    return balance(p);
}

void showAVL(ANode *p)
{
    if(!p)return;
    showAVL(p->left);
    cout<<p->key<<" ";
    showAVL(p->right);
}


// -------- B-TREE --------

struct BNode
{
    vector<int> key;
    vector<BNode*> child;
    bool leaf;

    BNode(bool l){leaf=l;}
};

class BTree
{
    BNode *root;

    bool search(BNode *p,int x)
    {
        if(!p)return false;

        int i=lower_bound(p->key.begin(),p->key.end(),x)
              -p->key.begin();

        if(i<p->key.size()&&p->key[i]==x)return true;
        if(p->leaf)return false;

        return search(p->child[i],x);
    }

    void split(BNode *p,int i)
    {
        BNode *y=p->child[i],*z=new BNode(y->leaf);
        int mid=y->key[T-1];

        z->key.assign(y->key.begin()+T,y->key.end());
        y->key.resize(T-1);

        if(!y->leaf)
        {
            z->child.assign(y->child.begin()+T,y->child.end());
            y->child.resize(T);
        }

        p->child.insert(p->child.begin()+i+1,z);
        p->key.insert(p->key.begin()+i,mid);
    }

    void add(BNode *p,int x)
    {
        int i=p->key.size()-1;

        if(p->leaf)
        {
            p->key.insert(
                lower_bound(p->key.begin(),p->key.end(),x),x
            );
        }
        else
        {
            while(i>=0&&x<p->key[i])i--;
            i++;

            if(p->child[i]->key.size()==2*T-1)
            {
                split(p,i);
                if(x>p->key[i])i++;
            }

            add(p->child[i],x);
        }
    }

    void show(BNode *p)
    {
        int i;

        for(i=0;i<p->key.size();i++)
        {
            if(!p->leaf)show(p->child[i]);
            cout<<p->key[i]<<" ";
        }

        if(!p->leaf)show(p->child[i]);
    }

    void clear(BNode *p)
    {
        if(!p)return;

        for(int i=0;i<p->child.size();i++)
            clear(p->child[i]);

        delete p;
    }

public:

    BTree(){root=NULL;}

    void insert(int x)
    {
        if(search(root,x))return;

        if(!root)root=new BNode(true);

        if(root->key.size()==2*T-1)
        {
            BNode *p=new BNode(false);
            p->child.push_back(root);
            split(p,0);
            root=p;
        }

        add(root,x);
    }

    void display()
    {
        if(root)show(root);
    }

    ~BTree(){clear(root);}
};


// -------- MAIN FUNCTION --------

int main()
{
    ANode *avl=NULL;
    BTree bt;
    int choice,x;

    do
    {
        cout<<"\n\n--- AVL AND B-TREE ---";
        cout<<"\n1. AVL Insert";
        cout<<"\n2. AVL Delete";
        cout<<"\n3. B-Tree Insert";
        cout<<"\n4. Display AVL";
        cout<<"\n5. Display B-Tree";
        cout<<"\n0. Exit";
        cout<<"\nChoice: ";
        cin>>choice;

        if(choice>=1&&choice<=3)
        {
            cout<<"Enter key: ";
            cin>>x;
        }

        if(choice==1)avl=insertAVL(avl,x);
        else if(choice==2)avl=deleteAVL(avl,x);
        else if(choice==3)bt.insert(x);
        else if(choice==4)
        {
            cout<<"AVL Tree: ";
            showAVL(avl);
        }
        else if(choice==5)
        {
            cout<<"B-Tree: ";
            bt.display();
        }
        else if(choice!=0)
            cout<<"Invalid choice!";

    }while(choice!=0);

    return 0;
}



/*
Output : 
--- AVL AND B-TREE ---
1. AVL Insert
2. AVL Delete
3. B-Tree Insert
4. Display AVL
5. Display B-Tree
0. Exit

Choice: 1
Enter key: 30

Choice: 1
Enter key: 20

Choice: 1
Enter key: 10

Choice: 4
AVL Tree: 10 20 30

Choice: 3
Enter key: 40

Choice: 3
Enter key: 50

Choice: 5
B-Tree: 40 50

Choice: 0
*/