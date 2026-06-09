#include <iostream>
#include <iomanip>
#include <stdlib.h>
using namespace std;

struct Node{
    int data;
    Node *next;
    Node (int x) : data(x), next(NULL){}
};

class ADTList{
private:
    Node *rear;
    Node *frOnt;
public:
    void makenull();
    void enqueue (int x);
    void dequeue();
    void display();
};

void ADTList::makenull(){
rear = NULL;
frOnt = NULL;
}

void ADTList::enqueue(int x){
Node *newNode;
newNode = new Node (x);

if (rear == NULL){
    rear = frOnt = newNode;
} else {
    rear ->next = newNode;
    rear = newNode;
}
cout << "Successfully Queued" << endl;
return;
}

void ADTList::dequeue(){
if (frOnt == NULL){
    cout << "The Queue is empty" << endl;
    return;
}
Node *p = frOnt;
frOnt = frOnt ->next;
delete (p);
cout << "Successfully Dequeued" << endl;
}

void ADTList::display(){
system ("cls");
cout << "Stack Contains:" << endl;
Node *p = frOnt;
int i = 1;

while (p!=NULL){
    cout << i++ << ".)" << p->data << endl;
    p = p->next;
}
system ("pause");
}

int menu(){
    int s;
    cout << "1.) Enqueue" << endl;
    cout << "2.) Dequeue" << endl;
    cout << "3.) Display" << endl;
    cout << "4.) Exit" << endl;
    cout << "Select [1-4]" << endl;
    cin >> s;

    return s;
}

int main (){
    int x;
    ADTList L;
    L.makenull();

    while (true){
        switch (menu()){
        case 1:
            system ("cls");
            cout << "Enter number: ";
            cin >> x;
            L.enqueue(x);
            system ("pause");
            break;
        case 2:
            system ("cls");
            L.dequeue();
            system ("pause");
            break;
        case 3:
            L.display();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid Input" << endl;
            system("pause");
            break;
        }
    }


return 0;

}
