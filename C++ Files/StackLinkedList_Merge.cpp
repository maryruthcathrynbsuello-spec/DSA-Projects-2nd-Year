#include <iostream>
// Merge linked list
using namespace std;

struct Record{
    int x;
};

struct Node{
    Node *next;
    Record data;
    Node (Record x) : data (x), next(NULL) {}

};

class SinglyLink{
public:
    Node *head;
    void add(Record x);
    void makenull();
    void display();
};

void SinglyLink::makenull(){
    head = NULL;
}

void SinglyLink::add(Record x){
    Node *p, *q, *newNode;
    p=q=head;
    newNode = new Node(x);

    while (p!=NULL && p->data.x < x.x){
        q=p;
        p = p->next;
    } if (p==head){
        head = newNode;
    } else {
        q->next = newNode;
    }
    newNode ->next = p;
}

void SinglyLink::display(){
    Node *p=head;

    while (p!=NULL){
        cout << p->data.x << " ";
        p = p->next;
    }
    cout << endl;
}

void mergeLists(SinglyLink L1, SinglyLink &L2){
    Node *p = L1.head;
    while (p!=NULL){
        L2.add(p->data);
        p = p->next;
    }
}

int menu(){
    int c;
    cout << "1. Add for List 1" << endl;
    cout << "2. Add for List 2" << endl;
    cout << "3. Merge Lists" << endl;
    cout << "4. Display all" << endl;
    cout << "5. Exit" << endl;
    cout << "Select [1-5]: ";
    cin >> c;
    return c;
}



int main (){
    SinglyLink S1;
    SinglyLink S2;
    S1.makenull();
    S2.makenull();
    Record x;
    while (true){
        system ("cls");
        switch (menu()){
        case 1:
            system ("cls");
            cout << "Enter Data for List 1: ";
            cin >> x.x;
            S1.add(x);
            break;
        case 2:
            system ("cls");
            cout << "Enter Data for List 2: ";
            cin >> x.x;
            S2.add(x);
            break;
        case 3:
            system ("cls");
            mergeLists(S1, S2);
            cout << "Merge Successfull" << endl;
            break;
        case 4:
            system ("cls");
            cout << "Data for List 1: " << endl;
            S1.display();
            system("pause");
            cout << "Data for List 2: " << endl;
            S2.display();
            system("pause");
            system ("paus e");
            break;
        case 5:
            exit(0);
            break;
        default:
            cout << "Invalid Input!" << endl;
            system("pause");

        }
}
return 0;
}
