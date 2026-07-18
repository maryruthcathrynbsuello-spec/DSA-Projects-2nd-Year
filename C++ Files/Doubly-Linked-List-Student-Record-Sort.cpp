#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

using namespace std;

struct Record {
    string name;
    int q1,q2,q3;
};

struct Node {
    Record data;
    Node *next;
    Node *prev;
    Node(Record x) : data(x), next(NULL), prev(NULL){}
};

class Link {
private:
    Node *head;
    Node *tail;
public:
    Link() : head(NULL), tail(NULL) {}
    void makeNull();
    void add(Record x);
    void del(string n);
    void display();
    void save();
    void load();
    float ave(int q1, int q2, int q3);
};

void Link :: makeNull() {
    head = NULL;
    tail = NULL;
}

float Link :: ave(int q1, int q2, int q3) {
    return (q1 + q2 + q3)/3.0;
}

void Link :: add(Record x) {
    Node *newNode = new Node(x);
    float newAve = ave(x.q1,x.q2,x.q3);
    if (head == NULL) {
        head = tail = newNode;

    } else if(newAve < ave(head->data.q1,head->data.q2,head->data.q3)) {
        newNode ->next = head;
        head ->prev = newNode;
        head = newNode;
    }
    else {
        Node *p;
        p= head;
        while(p ->next != NULL && ave(p->next->data.q1, p->next->data.q2, p->next->data.q3) <= newAve) {
            p = p->next;
        }
        newNode ->next = p -> next;
        newNode -> prev = p;
        if (p -> next == NULL) {
            tail = newNode;
        } else {
            p->next->prev =newNode;
        }
        p->next = newNode;

    }
    cout << "Succesfully Added" << endl;
}

void Link :: del(string n) {
    Node *p;
    if (head == NULL) {
        cout << "Not found" << endl;
        return;
    }
    while(p != NULL && p->data.name != n) {
        p = p->next;
    }
    if (p == head && p == tail) {
        head = tail = NULL;
    } else if(p == head) {
        head = head ->next;
        head ->prev = NULL;
    } else if(p == tail) {
        tail = tail->prev;
        tail ->next = NULL;
    } else {
        p->prev->next = p ->next;
        p->next->prev = p->prev;
    }
    delete(p);
    save();
    cout << "Succesffully deleted" << endl;
}

void Link :: save() {
    ofstream file("student.txt");
    Node *p;
    p = head;
    if (!file) {
        cout << "Not found" << endl;
        system("pause");
        return;
    }

    while(p != NULL) {
        file << p->data.name << "," << p->data.q1 << "," << p->data.q2<< "," << p->data.q3 << endl;
        p = p->next;
    }
    file.close();

}

void Link :: load() {
    ifstream file("student.txt");
    Record d;

    string line;
    while(getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string q1,q2,q3;
        getline(ss,d.name,',');
        getline(ss,q1,',');
        getline(ss,q2,',');
        getline(ss,q3,',');

        d.q1 = stoi(q1);
        d.q2 = stoi(q2);
        d.q3 = stoi(q3);
        add(d);
    }
    file.close();
}

void Link :: display(){
    system("cls");
    Node *p;
    p = head;
    int i = 1;
    cout << setw(5) << "No."
         << setw(20) << "NAME"
         << setw(10) << "QUIZ 1"
         << setw(10) << "QUIZ 2"
         << setw(10) << "QUIZ 3"
         << setw(10) << "AVERAGE"
         << setw(10) << "REMARKS"
         << endl;
    while (p != NULL) {
        float ave = (p->data.q1 + p->data.q2 + p->data.q3) / 3.0;
        cout << setw(5) << (to_string(i++) + ".)")
             << setw(20) << p->data.name
             << setw(10) << p->data.q1
             << setw(10) << p->data.q2
             << setw(10) << p->data.q3
             << setw(10) << fixed << setprecision(2) << ave
             << setw(10) << (ave >= 75 ? "Passed" : "Failed")
             << endl;
        p = p -> next;
    }
    system("pause");
}

int mainMenu() {
    system("cls");
    int s;
    cout << "Main Menu" << endl;
    cout << "1. Add" << endl;
    cout << "2. Del" << endl;
    cout << "3. Display" << endl;
    cout << "4. Exit" << endl;
    cin >> s;
    cin.ignore();
    return s;
}

int main() {
    Link l;
    l.makeNull();
    l.load();
    Record x;
    while(true) {
        switch(mainMenu()) {
        case 1:
            system("cls");
            cout << "Input name: ";
            getline(cin, x.name);
            cout << "input Quiz 1: ";
            cin >> x.q1;
            cout << "input Quiz 2: ";
            cin >> x.q2;
            cout << "input Quiz 3: ";
            cin >> x.q3;
            l.add(x);
            l.save();
            system("pause");
            break;
        case 2:
            system("cls");
            cout << "Input Name: ";
            getline(cin, x.name);
            l.del(x.name);
            break;
        case 3:
            l.display();
            break;
        case 4:
            exit(0);

        }
    }
}

