#include <iostream>

using namespace std;

struct Record {
    string name;
    int age;
};

struct List {
    Record data;
    List *next;
    List(Record x) : data(x) {}
};

class ADTLink {
private:
    List *head;
public:
    void makeNull();
    void add(Record x);
    void del(Record x);
    void display();
};

void ADTLink :: makeNull() {
    head = NULL;
}

void ADTLink :: add(Record x) {
    List *p, *q, *newNode;
    p = q = head;
    newNode = new List(x);
    while (p != NULL) {
        q = p;
        p = p -> next;
    }
    if (p == head){
        head = newNode;
    } else {
        q -> next = newNode;
    }
    newNode -> next = p;
    cout << "Succesfully Added" << endl;
}

void ADTLink :: del(Record x) {
    List *p, *q;
    p = q = head;
    while (p != NULL && (p -> data).name != x.name) {
        q = p;
        p = p -> next;
    }
    if (p == NULL) {
        cout << "not found" << endl;
        return;
    } else {
        if (p == head) {
            head = p -> next;
        } else {
            q -> next = p -> next;
        }
    }
    delete(p);
    cout << "Succesfully deleted" << endl;
}

void ADTLink :: display() {
    system("cls");
    List *p;
    p = head;
    int i = 1;
    while (p != NULL) {
        cout << i++ << ".) " << (p -> data).name << "     " << (p -> data).age << endl;
        p = p -> next;
    }

    system("pause");
}


int mainMenu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Insert Number" << endl;
    cout << "2. Delete Number" << endl;
    cout << "3. Display Number" << endl;
    cout << "4. Exit" << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}

int main() {
    ADTLink l;
    Record x;
    while(true) {
        system("cls");
        switch(mainMenu()) {
        case 1:
            system("cls");
            cout << "Input a Name: ";
            cin >> x.name;
            cout << "Input Age: ";
            cin >> x.age;
            l.add(x);
            system("pause");
            break;
        case 2:
            system("cls");
            cout << "Input a name: ";
            cin >> x.name;
            l.del(x);
            system("pause");
            break;
        case 3:
            l.display();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid Number";
            system("pause");
            break;
        }
    }
    return 0;
}
