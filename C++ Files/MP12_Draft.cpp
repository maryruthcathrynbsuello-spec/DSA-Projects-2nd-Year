#include <iostream>
using namespace std;

struct Node{
    string data;
    Node *left;
    Node *right;
    Node (string x) : data(x), left(NULL), right(NULL) {};
};

class BinaryTree{
private:
    Node *root;
public:

    BinaryTree() : root (NULL){}
    ~BinaryTree(){
        destroyTree(root);
    }

    void destroyTree(Node *n){
        if (n==NULL)
            return;
        destroyTree(n->left);
        destroyTree(n->right);
        delete(n);
    }

    Node* build();
    void infix(Node *n);
    void postfix(Node *n);
    void prefix(Node *n);
    int height(Node* n);
    void printLevel(Node* n, int level);
    void levelOrder(Node* root);
};

Node* BinaryTree::build(){
    cout<<"\nBinary Tree Successfully Built" << endl;

    root = new Node ("+");
    root->left = new Node ("/");
    root->right = new Node ("*");
    root->left->left = new Node ("8");
    root->left->right = new Node ("4");
    root->right->left = new Node ("6");
    root->right->right = new Node ("3");
    return root;
}


void BinaryTree::infix(Node *n){
    if (n==NULL) return;
    infix(n->left);
    cout<< n->data << " ";
    infix(n->right);
}


void BinaryTree::postfix(Node *n){
    if (n==NULL) return;
    postfix(n->left);
    postfix(n->right);
    cout<< n->data << " ";
}

void BinaryTree::prefix(Node *n){
    if (n==NULL) return;
    cout<< n->data << " ";
    prefix(n->left);
    prefix(n->right);
}



int BinaryTree::height(Node* n){
    if(n == NULL) return 0;
    int lHeight = height(n->left);
    int rHeight = height(n->right);
    return (lHeight > rHeight ? lHeight : rHeight) + 1;
}

void BinaryTree::printLevel(Node* n, int level){
    if(n == NULL) return;
    if(level == 1)
        cout << n->data << " ";
    else if(level > 1){
        printLevel(n->left, level-1);
        printLevel(n->right, level-1);
    }
}

void BinaryTree::levelOrder(Node* root){
    int h = height(root);
    for(int i = 1; i <= h; i++){
        printLevel(root, i);
    }
}

int main(){
    BinaryTree bt;
    Node *r = bt.build();

    cout<<"\nIn-fix traversal: ";
    bt.infix(r);
    cout<<"\nPost-fix traversal: ";
    bt.postfix(r);
    cout<<"\nPre-fix traversal: ";
    bt.prefix(r);
    cout<<"\nLevel-order traversal: ";
    bt.levelOrder(r);

    return 0;
}
