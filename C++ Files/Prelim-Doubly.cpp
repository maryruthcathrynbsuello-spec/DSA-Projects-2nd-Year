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
    List *prev;
    List(Record x) : data(x), next(NULL), prev(NULL) {}
};

class ADTLink {
private:
    List *head;
    List *tail;
public:
    void makeNull();
    void add(Record x);
    void del(string n);
    void display();
    void update();
    void save();
    void retrieve();
};

void ADTLink :: makeNull(){
    head = NULL;
    tail = NULL;
}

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
    List *newNode = new List(x);
    if (head == NULL){
        head = tail = newNode;
    } else {
        tail ->next = newNode;
        newNode ->prev = tail;
        tail = newNode;

    }
    cout << "Succesfully Added" << endl;
}

void ADTLink :: del(string n) {
    List *p = head;
    while (p != NULL && p ->data.name != n) {
        p = p -> next;
    }
    if (p == NULL) {
        cout << "not found" << endl;
        return;
    }

    if (p == head && p == tail) {
        head = tail = NULL;
    } else if (p == head) {
        head = head -> next;
        head ->prev = NULL;
    } else if (p == tail) {
        tail = tail ->prev;
        tail ->next = NULL;
    } else {
        p->prev->next = p -> next;
        p ->next->prev = p ->prev;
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

}

int updateMenu() {
    int s;
    cout << endl << "1. Change Grade" << endl;
    cout << "2. Back to Menu" << endl;
    cout << "Input 1 - 2: ";
    cin >> s;
    cin.ignore();
    return s;
}


void ADTLink :: update() {
    List *p = head;
    if (head == NULL){
        cout << "List is empty" << endl;
        return;
    }
    Record x;
    do {
        display();
        switch(updateMenu()){
        case 1:
            do {
                display();
                cout << endl << "Input Name: ";
                getline(cin, x.name);
                 p = head;
                while(p != NULL && p->data.name != x.name) {
                    p = p->next;
                }
                if (p == NULL) {
                    cout << "Not found" << endl;
                    system("pause");
                }
            } while (p == NULL);

            cout << "Enter q1: ";
            cin >> x.q1;
            cout << "Enter q2: ";
            cin >> x.q2;
            cout << "Enter q3: ";
            cin >> x.q3;
            p->data = x;
            save();
            break;
        case 2:
            return;
        default:
            break;
        }
    } while(true);
}

int mainMenu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Insert Record" << endl;
    cout << "2. Delete Record" << endl;
    cout << "3. Display Record" << endl;
    cout << "4. Update Record" << endl;
    cout << "5. Exit" << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}

int main() {
    ADTLink l;
    l.makeNull();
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
            system("pause");
            break;
        case 4:
            l.update();
            break;
        case 5:
            exit(0);
        default:
            cout << "Invalid Number";
            system("pause");
            break;
        }
    }
    return 0;
}
