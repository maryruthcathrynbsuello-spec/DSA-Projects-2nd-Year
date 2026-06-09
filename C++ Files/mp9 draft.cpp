#include <iostream>
#include <iomanip>
#include <stdlib.h>
using namespace std;

struct Node{
    int data;
    Node *prev;
    Node (int x) : data(x), prev(NULL){}
};

class ADTList{
private:
    Node *top;
public:
    void makenull();
    void push (int x);
    void pop();
    void display();
};

void ADTList::makenull(){
top = NULL;
}

void ADTList::push(int x){
 Node *newNode;
 newNode = new Node(x);

 if (top == NULL){
    top = newNode;
 } else {
    newNode -> prev = top;
    top = newNode;
 }
 cout << "Successfully Added" << endl;
 return;

}

void ADTList::pop(){
if (top==NULL){
    cout << "The Stack is Empty" << endl;
    system ("pause");
    return;
}
Node *p = top;
top = top -> prev;
delete (p);
cout << "Successfully popped" << endl;
}

void ADTList::display(){
system ("cls");
cout << "Stack Contains:" << endl;
Node *p;
p = top;
int i = 1;

while (p!=NULL){
    cout << i++ << ".)" << p->data << endl;
    p = p->prev;
}
system ("pause");
}

int menu(){
    int s;
    cout << "1.) Push" << endl;
    cout << "2.) Pop" << endl;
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
            L.push(x);
            system ("pause");
            break;
        case 2:
            system ("cls");
            L.pop();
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
