#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// SINGLY LINKED LIST
struct Record {
    string name;
    int q1, q2, q3;

};

struct List {
    Record data;
    List* next;
    List(Record x) : data(x), next (NULL){}
};

class myList  {
private:
    List* head;
public:
    void makenull();
    void add(Record x);
    void del(Record x);
    void display();
};

void myList :: makenull(){
    head = NULL;
}

void myList :: add (Record x){
    List *p, *q, *newNode;
    p=q=head;

    newNode = new List(x);

    while (p!=NULL){
        q=p;
        p=p->next;
    }
    if (p==head){
        head = newNode;
    }
    else {
        q->next = newNode;
    }
    newNode ->next = p;
}

void myList :: del (Record x){
    List *p, *q;
    p=q=head;

    while (p!=NULL && (p->data).name !=x.name){
       q = p;
       p = p->next;
    }
    if (p==NULL){
        cout << "Not Found" << endl;
        system ("pause");
        return;
    }
    else  {
        q->next = p->next;
    }
    delete (p);
    cout <<"deleted successfully" << endl;
    system ("pause");
}

void myList :: display(){
    List *p;
    p=head;

    int i = 0;
    while (p!=NULL){
        cout << i+1 << ". " << p->data.name
             << setw(10) << p->data.q1
             << setw(10) << p->data.q2
             << setw(10) << p->data.q3 << endl;
        p = p->next;
    }
    system ("pause");
}


int menu(){
    int s;
    cout << "1. add" << endl;
    cout << "2. del" << endl;
    cout << "3. display" << endl;
    cout << "4. exit" << endl;
    cout << "PICK [1-4]" << endl;
    cin >> s;
    return s;
}


int main () {
   Record x;
   myList l;
   l.makenull();
   while(true){
        switch(menu()){
        case 1:
            cout<<"Enter Name: " << endl;
            cin >> x.name;
            cout << "Enter Quiz 1: " << endl;
            cin >> x.q1;
            cout << "Enter Quiz 1: " << endl;
            cin >> x.q2;
            cout << "Enter Quiz 1: " << endl;
            cin >> x.q3;
            l.add(x);
            break;
        case 2:
            cout<<"Enter Name: " << endl;
            cin >> x.name;
            l.del(x);
            break;
        case 3:
            l.display();
            break;
        case 4:
            exit(0);
        default:
            cout << "wrong input" << endl;
            system ("pause");
        }
   }

return 0;
};
