#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct TNode{
    char ch;
    int freq;
    TNode *left;
    TNode *right;
    TNode() : ch('\0'),left(NULL), right(NULL) {}
};

struct Node {
    TNode *data;
    Node *next;
    Node(TNode *d) : data(d), next(NULL) {}
};

class Queue{
private:
    Node *frontt;
public:
    Queue() : frontt(NULL) {}
    void enqueue(TNode *tNode);
    void buildTree();
    TNode* dequeue();
    void display();
    void prefix(TNode *n);
    void countFrequency(const string filename);
};

void Queue :: enqueue(TNode *tNode) {
    Node *newNode = new Node(tNode);
    Node *p, *q;
    p = q = frontt;
    while(p != NULL && p->data->freq <= tNode ->freq) {
        q = p;
        p = p ->next;
    }
    if (p == frontt) {
        frontt = newNode;
    } else {
        q ->next = newNode;
    }
    newNode->next = p;
    buildTree();
}

void Queue :: buildTree() {
    if (frontt ->next == NULL) {
        return;
    }
    TNode *left = dequeue();
    TNode *right = dequeue();
    int sum = (left->freq) + (right ->freq);
    TNode *newTNode = new TNode();
    newTNode->freq = sum;
    newTNode->left = left;
    newTNode->right = right;
    enqueue(newTNode);
}

TNode* Queue :: dequeue() {
    if (frontt == NULL) {
        return NULL;
    }
    Node *p = frontt;
    frontt = frontt -> next;
    TNode *q = p->data;
    delete p;
    return q;
}

void Queue :: display() {
    system("cls");
    Node *p = frontt;

    cout << left << setw(15) << "Characters" << setw(15) << "Frequency" << endl;
    prefix(frontt->data);
    cout << endl;
    system("pause");
}

void Queue :: prefix(TNode *n){
    cout << left;
    if (n == NULL) return;
    cout << setw(15) << n->ch << setw(15) << n->freq << endl;
    prefix(n->left);
    prefix(n->right);
}


void Queue :: countFrequency(const string filename){
    int charArray[256] = {0};
    char ch;

    ifstream fp(filename);
    if (!fp){
        cout << "File Error.\n";
        system ("pause");
    }
    while (fp.get(ch)){
        charArray[ch]++;
    }
    fp.close();

    for (int i = 0; i<256; i++)
        if (charArray[i]>0){
            TNode *newNode = new TNode();
            newNode->freq = charArray[i];
            newNode->ch = char(i);
            enqueue(newNode);
    }

}

int menu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Enqueue" << endl;
    cout << "2. Dequeue" << endl;
    cout << "3. Display" << endl;
    cout << "4. Exit" << endl;
    cout << "Input 1-4: ";
    cin >> s;
    return s;
}

int main (){
    Queue q;
    string x;
    while(true) {
        switch(menu()) {
        case 1:
            system("cls");
            cout << "Enter Filename: ";
            cin >> x;
            q.countFrequency(x);
            cout << "Succesfully Enqueued" << endl;
            system("pause");
            break;
        case 2:
            q.dequeue();
            break;
        case 3:
            q.display();
            break;
        case 4:
            exit(0);
        }
    }
}
