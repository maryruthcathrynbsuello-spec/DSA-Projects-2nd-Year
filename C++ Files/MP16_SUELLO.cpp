#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c = '\0', int f = 0) : ch(c), freq(f), left(NULL), right(NULL) {}
};

struct Queue {
    Node *tr;
    Queue *next;
    Queue(Node *t) : tr(t), next(NULL) {}
};

class PrioQueue {
private:
    Queue *fron;

public:
    PrioQueue() : fron(NULL) {}
    void countFreq(const string filename);
    void enqueue(Node* x);
    Node* dequeue();
    void buildTree();
    void preOrder(Node* n, string code);
    void display();
};

void PrioQueue::countFreq(const string filename) {
    int freq[256] = {0};
    bool seen[256] = {0};
    char order[256];
    int orderCount = 0;

    char c;
    ifstream fp(filename);
    if (!fp) {
        cout << "File Error\n";
        system("pause");
        return;
    }

    while (fp.get(c)) {
        unsigned char uc = (unsigned char)c;
        if (!seen[uc]) {
            seen[uc] = true;
            order[orderCount++] = c;
        }
        freq[uc]++;
    }
    fp.close();

    for (int i = 0; i < orderCount; i++) {
        unsigned char uc = (unsigned char)order[i];
        Node* newNode = new Node(order[i], freq[uc]);
        enqueue(newNode);
    }
}


void PrioQueue::enqueue(Node* x) {
    Queue* newNode = new Queue(x);
    Queue *p = fron, *q = NULL;

    while (p != NULL && p->tr->freq <= x->freq) {
        q = p;
        p = p->next;
    }

    if (p == fron) {
        fron = newNode;
    } else {
        q->next = newNode;
    }
    newNode->next = p;
}


Node* PrioQueue::dequeue() {
    if (fron == NULL) return NULL;
    Queue* p = fron;
    fron = fron->next;
    Node* t = p->tr;
    delete p;
    return t;
}


void PrioQueue::buildTree() {
    while (fron && fron->next) {
        Node* left = dequeue();
        Node* right = dequeue();

        Node* newNode = new Node('\0', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        enqueue(newNode);
    }
}

void PrioQueue::preOrder(Node* n, string code) {
    if (!n) return;

    if (n->ch != '\0') {
        string cod;
        if (n->ch == ' ') cod = "space";
        else if (n->ch == '\n') cod = "\\n";
        else cod = string(1, n->ch);

        cout << setw(12) << cod
             << setw(12) << code << endl;
    }

    preOrder(n->left, code + "0");
    preOrder(n->right, code + "1");
}


void PrioQueue::display() {
    system("cls");
    if (!fron) {
        cout << "Queue is empty!\n";
        system("pause");
        return;
    }

    cout << left;
    cout << setw(12) << "Characters" << setw(12) << "Code Words" << endl;
    preOrder(fron->tr, "");
    cout << endl;
    system("pause");
}


int menu() {
    int s;
    system("cls");
    cout << "Menu\n";
    cout << "1. Generate Huffman Tree\n";
    cout << "2. Display Code Words\n";
    cout << "3. Exit\n";
    cout << "Input 1-3: ";
    cin >> s;
    return s;
}


int main() {
    string filename;
    PrioQueue pq;

    while (true) {
        switch (menu()) {
        case 1:
            system("cls");
            cout << "Enter a .txt file" << endl;
            cout << "Enter filename: ";
            cin >> filename;
            pq.countFreq(filename);
            pq.buildTree();
            cout << "File Found" << endl;
            system ("pause");
            break;

        case 2:
            pq.display();
            break;

        case 3:
            exit(0);

        default:
            cout << "Invalid Input!\n";
            system("pause");
            break;
        }
    }
}
