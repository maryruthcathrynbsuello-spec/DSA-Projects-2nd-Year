#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

struct Record {
    string name;
    int q1,q2,q3;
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
    ADTLink() : head(NULL) {}
    ~ADTLink() {
        List *p, *t;
        p = head;
        while (p != NULL) {
            t = p;
            p = p->next;
            delete(t);
        }
        head = NULL;
    }
    void add(Record x);
    void del(string n);
    void display();
    void save();
    void retrieve();
};


void ADTLink :: save() {
    ofstream oFile("studRec.txt");
    List *p = head;
    if (!oFile) {
        cout << "Error File" << endl;
        system("pause");
        return;
    }

    while (p != NULL) {
        oFile << p->data.name << "," << p->data.q1 << "," << p->data.q2 << "," << p->data.q3 << endl;
        p = p->next;
    }
    oFile.close();
}

void ADTLink :: retrieve() {
    ifstream iFile("studRec.txt");
    string line;
    Record d;
    while(getline(iFile, line)){
        if (line.empty()){
            continue;
        }
        stringstream ss(line);
        string q1,q2,q3;
        getline(ss, d.name, ',');
        getline(ss, q1, ',');
        getline(ss, q2, ',');
        getline(ss, q3, ',');
        d.q1 = stoi(q1);
        d.q2 = stoi(q2);
        d.q3 = stoi(q3);
        add(d);
    }
    iFile.close();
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

void ADTLink :: del(string n) {
    List *p, *q;
    p = q = head;
    while (p != NULL && p ->data.name != n) {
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
    save();
    cout << "Succesfully deleted" << endl;
}

void ADTLink :: display() {
    system("cls");
    List *p;
    p = head;
    int i = 1;
    cout << left;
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
    cout << "Menu" << endl;
    cout << "1. Insert Record" << endl;
    cout << "2. Delete Record" << endl;
    cout << "3. Display Record" << endl;
    cout << "4. Exit" << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}

int main() {
    ADTLink l;
    l.retrieve();
    Record x;
    while(true) {
        system("cls");
        switch(mainMenu()) {
        case 1:
            system("cls");
            cin.ignore();
            cout << "Input a Name: ";
            getline(cin, x.name);
            cout << "Input Quiz 1: ";
            cin >> x.q1;
            cout << "Input Quiz 2: ";
            cin >> x.q2;
            cout << "Input Quiz 3: ";
            cin >> x.q3;
            l.add(x);
            l.save();
            system("pause");
            break;
        case 2:
            system("cls");
            cin.ignore();
            cout << "Input a Name: ";
            getline(cin, x.name);
            l.del(x.name);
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
