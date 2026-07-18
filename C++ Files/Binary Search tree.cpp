#include <iostream>

using namespace std;

struct Node{
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(NULL), right(NULL){}
};


class BinaryTree{
public:
    Node* root;
    void makeNull();
    void add(int x);
    void inOrder(Node* n);
    void display();
};

void BinaryTree :: makeNull() {
    root = NULL;
}

void BinaryTree :: add(int x) {
    Node *r, *p, *newNode = new Node(x);
    r = p = root;
    if (root == NULL) {
        root = newNode;
        return;
    }

    while(r != NULL) {
        p = r;
        if (r->data > x) {
            r = r->left;
        } else {
            r = r ->right;
        }
    }
    if(p->data > x) {
        p ->left = newNode;
    } else {
        p->right = newNode;
    }

}

void BinaryTree :: display() {
    inOrder(root);
}

void BinaryTree :: inOrder(Node* n) {
    if(n==NULL){
        return;
    }
    inOrder(n->left);
    cout << n->data << "  ";
    inOrder(n->right);
}

int menu() {
    int s;
    system("cls");
    cout << "1. Input in Tree 1" << endl;
    cout << "2. Input in Tree 2" << endl;
    cout << "3. Display" << endl;
    cout << "4. Merge" << endl;
    cout << "Input a number: ";
    cin >> s;
    return s;
}

void mergeNode(Node *node, BinaryTree &t2) {
    if (node == NULL) {
        return;
    }
    t2.add(node->data);
    mergeNode(node ->left, t2);
    mergeNode(node ->right, t2);
}

void mergeTree(BinaryTree &t1, BinaryTree &t2) {
    mergeNode(t1.root, t2);
}


int main() {
    BinaryTree tree1;
    BinaryTree tree2;

    tree1.makeNull();
    tree2.makeNull();
    int x;
    while(true) {
        switch(menu()) {
        case 1:
            system("cls");
            cout << "Input a number: ";
            cin >> x;
            tree1.add(x);
            break;
        case 2:
            system("cls");
            cout << "Input a number: ";
            cin >> x;
            tree2.add(x);
            break;
        case 3:
            system("cls");
            cout << "Tree1: ";
            tree1.display();
            cout << endl <<  "Tree2: ";
            tree2.display();
            cout << endl;
            system("pause");
            break;
        case 4:
            mergeTree(tree1, tree2);
            break;
        case 5:
            exit(0);
        }
    }
}
