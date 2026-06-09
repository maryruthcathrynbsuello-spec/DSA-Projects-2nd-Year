#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct TNode{
    char ch;
    int freq;
    TNode *left;
    TNode *right;
    TNode(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}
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
    void enqueue(char c, int f);
    void dequeue();
    void display();
    void countFrequency(const string filename);
};

void Queue :: enqueue(char c, int f) {
    TNode *tNode = new TNode(c, f);
    Node *newNode = new Node(tNode);
    Node *p, *q;
    p = q = frontt;
    while(p != NULL && p->data->freq <= f) {
        q = p;
        p = p ->next;
    }
    if (p == frontt) {
        frontt = newNode;
    } else {
        q ->next = newNode;
    }
    newNode->next = p;
}

void Queue :: dequeue() {
    if (frontt == NULL) {
        return;
    }

    Node *p = frontt;
    frontt = frontt -> next;
    delete p;
}

void Queue :: display() {
    system("cls");
    Node *p = frontt;

    cout << left << setw(0) << "No." << setw(15) << "Characters" << setw(15) << "Frequency" << endl;
    int i = 1;
    while (p != NULL) {
        cout << setw(1) << i++ << ".) "<< setw(15) << p->data->ch  << setw(15) << p->data->freq <<  endl;
        p = p->next;
    }
    system("pause");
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
        if (int(charArray[i]) > 0){
            enqueue(char(i), charArray[i]);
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
