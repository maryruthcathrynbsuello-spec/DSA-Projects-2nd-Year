#include <iostream>

using namespace std;

struct Node {
     int data;
     Node *next;
     Node(int x) : data(x), next(NULL) {}
};

class List {
public:
    Node *head;
    void add(int x);
    void display();
    void makeNull();
};

void List :: makeNull() {
    head = NULL;
}

void List :: add(int x) {
    Node *p, *q, *newNode;
    p = q = head;
    newNode = new Node(x);

    while(p != NULL && p->data < x) {
        q = p;
        p = p->next;
    }
    if (p == head) {
        head = newNode;
    } else {
        q ->next = newNode;
    }
    newNode ->next = p;
}

void List :: display() {
    Node *p = head;
    while(p != NULL) {
        cout << p->data << " ";
        p = p ->next;
    }
    cout << endl;
}

void mergeList(List L1, List &L2) {
    Node *p = L1.head;
    while(p != NULL) {
        L2.add(p->data);
        p = p->next;
    }
}

int menu() {
    system("cls");
    int s;
    cout << "1. Insert 1" << endl;
    cout << "2. Insert 2" << endl;
    cout << "3. Display All" << endl;
    cout << "4. Merge" << endl;
    cout << "5. Exit " << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}

int main() {
    List L1;
    List L2;
    L1.makeNull();
    L2.makeNull();
    int i;
    while(true) {
        switch(menu()) {
        case 1:
            system("cls");
            cout << "Enter for List 1: ";
            cin >> i;
            L1.add(i);
            break;
        case 2:
            system("cls");
            cout << "Enter for List 2: ";
            cin >> i;
            L2.add(i);
            break;
        case 3:
            system("cls");
            cout << "Arr 1: ";
            L1.display();
            cout << "Arr 2: ";
            L2.display();
            system("pause");
            break;
        case 4:
            system("cls");
            mergeList(L1, L2);
            cout << "merge successful" << endl;
            system("pause");
            break;
        case 5:
            exit(0);
            break;
        default:
            cout << "Invalid Input" << endl;
            system ("pause");
        }

    }

}
