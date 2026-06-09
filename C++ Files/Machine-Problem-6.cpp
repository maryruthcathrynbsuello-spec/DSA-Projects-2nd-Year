#include <iostream>
#include <fstream>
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
    void save();
    void load();
    void add(Record x);
    void update(Record x);
    void del(Record x);
    void display();
};

void ADTLink :: makeNull() {
    head = NULL;
}

void ADTLink :: save(){
    ofstream file("MP6Record.txt");
    if (!file) {
        return;
    }
    List *p;
    p = head;
    while(p != NULL) {
        file << (p ->data).name << "\n" <<(p ->data).age << endl;
        p = p ->next;
    }
    file.close();
}

void ADTLink :: load() {
    ifstream file("MP6Record.txt");
    if (!file) {
        save();
        return;
    }
    Record newRecord;
    while(file >> newRecord.name >> newRecord.age) {
        add(newRecord);
    }
    file.close();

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
    save();
    cout << "Succesfully Added" << endl;
}

int updateMenu() {
    int s;
    cout << endl << "Update Menu" << endl;
    cout << "1.) Change Age" << endl;
    cout << "2.) Back to Menu" << endl;
    cout << "Select 1-2: ";
    cin >> s;
    return s;
}

void ADTLink :: update(Record x) {
    List *p;
    p = head;
    if (p == NULL) {
        cout << "The list is empty" << endl;
        system("pause");
        return;
    }
    do {
        Record x;
        display();
        switch(updateMenu()){
        case 1:
            do{
                system("cls");
                display();
                cout << "Input name: ";
                cin >> x.name;
                p = head;
                while (p != NULL && (p -> data).name != x.name){
                    p = p -> next;
                }
                if (p == NULL) {
                    cout << "Not in the list" << endl;
                    system("pause");
                }
            } while(p == NULL);
            cout << "Input new age: ";
            cin >> x.age;
            p ->data.age = x.age;
            save();
            cout << "Updated the list" << endl;
            system("pause");
            break;
        case 2:
            return;
        default:
            cout << "Invalid input" << endl;
            system("pause");
            break;
        }
    } while (true);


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
    save();
    cout << "Succesfully deleted" << endl;
}

void ADTLink :: display() {
    system("cls");
    cout << "====List====" << endl;
    cout << "NAME" << "     " << "AGE" << "     " << "REMARKS" << endl;
    List *p;
    p = head;
    int i = 1;
    while (p != NULL) {
        cout << i++ << ".) " << (p -> data).name << "     " << (p -> data).age << "     " << ((p -> data).age < 18 ? "MINOR" : "ADULT") << endl;
        p = p -> next;
    }
}


int mainMenu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Insert" << endl;
    cout << "2. Update" << endl;
    cout << "3. Delete" << endl;
    cout << "4. Display" << endl;
    cout << "5. Exit" << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}


int main() {
    ADTLink l;
    l.makeNull();
    l.load();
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
            l.update(x);
            break;
        case 3:
            system("cls");
            cout << "Input a Name: ";
            cin >> x.name;
            l.del(x);
            system("pause");
            break;
        case 4:
            l.display();
            system("pause");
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
