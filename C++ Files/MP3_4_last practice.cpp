#include <iostream>

using namespace std;

struct Record{
    string name;
    int age;
};
struct List{
    Record data;
    List* next;
    List (Record x) : data (x){}
};

class ADTLink {
private:
    List* head;
public:

    void makenull();
    void add(Record x);
    void del(Record x);
    void display();
};

void ADTLink ::makenull(){
    head = NULL;
}

void ADTLink ::add(Record x){
    List* p, *q, *newNode;
    p = q = head;
    newNode = new List(x);
    while(p != NULL){
        q = p;
        p = p -> next;
    } if (p==head){
        head = newNode;
    } else {
        q->next = newNode;
    }
    newNode-> next = p ;
}

void ADTLink :: del(Record x){
    List *q, *p;
    p = q = head;
    while(p != NULL && (p->data).name != x.name){
        q = p;
        p = p -> next;
    } if (p==NULL){
        cout << "Not found. " << endl;
        system("pause");

        return;
    } else{
        if (p==head){
            head = p -> next;
        }else{
            q-> next = p -> next;
        }
    } delete(p);
    cout << "Sucessfully deleted" << endl;
    system("pause");
}

void ADTLink :: display (){
    system("cls");
    List *p;
    p = head;
    int i = 1;
    while(p != NULL){
        cout << i++ << ".)" << (p->data).name << "  " << (p->data).age << endl;
        p = p -> next;
    }
    system("pause");
}

int menu(){
    system ("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Add" << endl;
    cout << "2. Delete" << endl;
    cout << "3. Display" << endl;
    cout << "4. Exit" << endl;
    cout << "Select [1-4]" << endl;
    cin >> s;

    return s;
}



int main(){
    Record x;
    ADTLink L;
    L.makenull();
    while (true){
        system ("cls");
        switch (menu()){
        case 1:
            cout << "Input Name: ";
            cin >> x.name;
            cout << "Input Age: ";
            cin >> x.age;
            L.add(x);
            break;
        case 2:
            cout << "Input Name: ";
            cin >> x.name;
            L.del(x);
            break;
        case 3:
            L.display();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid Input" << endl;
            system ("pause");
        }
    }
return 0;
}
