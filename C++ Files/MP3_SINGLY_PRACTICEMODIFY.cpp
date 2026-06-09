#include <iostream>

using namespace std;

struct List{
    int data;
    struct List *next;
    List (int x): data (x){}
};

class SinglyLinked{
private:
    List *head;
public:
    void makeNull();
    void add(int x);
    int addPlace(int x);
    void del(int x);
    void cuntNodes();
    void display();
};

void SinglyLinked::makeNull(){
    head = NULL;
}

void SinglyLinked::add(int x){
    List *p,*q, *newNode;
    p=q=head;
    newNode = new List (x);

    while (p!=NULL){
       q = p;
       p = p->next;
    } if (p==head){
        head = newNode;
    } else {
        q->next = newNode;
    }
    newNode->next = p;
}

int SinglyLinked::addPlace(int x){
    List *p, *q, *newNode;
    p=q=head;
    newNode = new List(x);
    int pos;
    int cntr = 1;

    cout << "What position do you want to put it? ";
    cin >> pos;
    //if sa head
    if (pos == 1){
        newNode->next = head;
        head = newNode;
        return pos;
    }
    // if sa gitna
    p=head;
    while (p!=NULL && cntr < pos - 1){
        p=p->next;
        cntr++;
    } if (p == NULL){
        cout << "Position not found" << endl;
        delete newNode;
        return -1;
    }
    newNode->next = p->next;
    p->next = newNode;
    return pos;

}

void SinglyLinked::cuntNodes(){
    List *p, *q;
    p=q=head;
    int cntr = 0;
    while(p!=NULL){
        p = p->next;
        cntr++;
    }
    cout << "The List contains " << cntr << " datas" << endl;
}

void SinglyLinked::del(int x){
    List *p, *q;
    p=q=head;
    while (p!=NULL && p->data !=x){
        q=p;
        p = p->next;
    } if (p==NULL){
        cout << "Not found" << endl;
        system ("pause");
    } else{
        if(p==head){
            head = p->next;
        } else {
        q->next = p->next;
        }
    }
    delete (p);
}

void SinglyLinked::display(){
    List *p, *q;
    int temp;
    if (head == NULL){
        cout << "The LIst is Empty" << endl;
        system ("pause");
        return;
    }

    for (p=head; p!=NULL; p = p->next){
        for (q=head; q!=NULL; q = q ->next){
            if (p->data > q->data){
                temp = p->data;
                p->data = q->data;
                q->data = temp;
            }
        }
    }

        int i = 1;
        for (p=head; p!=NULL; p=p->next){
        cout << i++ << ".)" << p->data << endl;
        }

    cuntNodes();
    system ("pause");
}


int menu (){
    int s;
        cout <<"1.Add" << endl;
        cout <<"2.Add on a position" << endl;
        cout <<"3.Delete" << endl;
        cout <<"4. Display" << endl;
        cout <<"5. Exit" << endl;
        cout <<"Select [1-5]: " << endl;
        cin >> s;
        return s;
}



int main (){
        int x;
        SinglyLinked L;
        L.makeNull();
        while (true){
            system ("cls");
            switch (menu()){
                case 1:
                    cout<<"Input x:"<< endl;
                    cin >> x;
                    L.add(x);
                    break;
                case 2:
                    cout<<"Input x:"<< endl;
                    cin >> x;
                    L.addPlace(x);
                    break;
                case 3:
                    cout<<"Input x:"<< endl;
                    cin >> x;
                    L.del(x);
                    break;
                case 4:
                    L.display();
                    break;
                case 5:
                    exit(0);
                default:
                    cout <<"Invalid Input. Try again" << endl;
                    system ("pause");
            }

        }
    return 0;
}
