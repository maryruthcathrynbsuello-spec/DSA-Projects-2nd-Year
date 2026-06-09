#include <iostream>
#include <fstream>
#define MAX 15

using namespace std;

struct Record {
    string name;
    int age;
};

struct LIST {
    Record data[MAX];
    int last;
    LIST() : last(-1) {};
};

class ADTlist {
private:
    int locate(string x);
    bool isFull();
    bool isEmpty();
public:
    LIST l;
    void add(Record x);
    void del(string name);
    void display();
    void saveFile();
    void loadFile();
    void update(Record x);
};

void ADTlist::saveFile() {
    ofstream file("StudRec_5.txt");
    if (!file) {
        cout << "File not found" << endl;
        system("pause");
        return;
    }
    file << l.last << endl;
    for (int i = 0; i <= l.last; i++) {
        file << l.data[i].name << endl;
        file << l.data[i].age << endl;
    }
    file.close();
}

void ADTlist::loadFile() {
    ifstream file("StudRec_5.txt");
    if (!file) {
        saveFile();
        return;
    }
    int c;
    file >> c;
    file.ignore();
    l.last = -1; // reset before loading
    for (int i = 0; i <= c; i++) {
        getline(file, l.data[i].name);
        file >> l.data[i].age;
        file.ignore();
        l.last++;
    }
    file.close();
}

void ADTlist::update(Record x) {
    if (isEmpty()) {
        cout << "This list is empty" << endl;
        system("pause");
        return;
    }

    display();
    cout << "Enter name: ";
    cin >> x.name;

    int pos = locate(x.name);
    if (pos == -1) {
        cout << "Record Not found" << endl;
        system("pause");
    } else {
        cout << "Enter new age: ";
        cin >> x.age;
        l.data[pos].age = x.age;
        saveFile();
        cout << "Record Updated Successfully" << endl;
        system("pause");
    }
}

void ADTlist::add(Record x) {
    if (isFull()) {
        cout << "The list is full" << endl;
    } else {
        if (locate(x.name) != -1) {
            cout << "This Record is already in the list" << endl;
        } else {
            l.last++;
            l.data[l.last] = x;  // assign whole record
            cout << "Added to the list" << endl;
        }
    }
    saveFile();
    return;
}

void ADTlist::del(string name) {
    if (isEmpty()) {
        cout << "The List is empty" << endl;
    } else {
        int p = locate(name);
        if (p != -1) {
            for (int i = p; i < l.last; i++) {
                l.data[i] = l.data[i + 1];
            }
            l.last--;
            cout << "Deleted from the list" << endl;
        } else {
            cout << "Not found" << endl;
        }
    }
    saveFile();
    return;
}

void ADTlist::display() {
    system("cls");
    cout << "====List====" << endl;
    cout << "NAME" << "     " << "AGE" << "     " << "REMARKS" << endl;
    for (int i = 0; i <= l.last; i++) {
        string remarks = "ADULT";
        if (l.data[i].age < 18) {
            remarks = "MINOR";
        }
        cout << i + 1 << ".) " << l.data[i].name << "     " << l.data[i].age << "     " << remarks << endl;
    }
    system("pause");
    return;
}

int ADTlist::locate(string x) {
    for (int i = 0; i <= l.last; i++) {
        if (l.data[i].name == x) {
            return i;
        }
    }
    return -1;
}

bool ADTlist::isEmpty() {
    if (l.last == -1) {
        return true;
    } else {
        return false;
    }
}

bool ADTlist::isFull() {
    if (l.last == MAX - 1) {
        return true;
    } else {
        return false;
    }
}

int mainMenu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Insert Record" << endl;
    cout << "2. Delete Record" << endl;
    cout << "3. Update Record" << endl;
    cout << "4. Display Record/s" << endl;
    cout << "5. Exit" << endl;
    cout << "Input 1 - 5: ";
    cin >> s;
    return s;
}

int main() {
    ADTlist l;
    Record r;
    l.loadFile();
    while (true) {
        system("cls");
        switch (mainMenu()) {
        case 1:
            system("cls");
            cout << "Input a Name: ";
            cin >> r.name;
            cout << "Input Age: ";
            cin >> r.age;
            l.add(r);
            system("pause");
            break;
        case 2: {
            string name;
            system("cls");
            cout << "Input a Name: ";
            cin >> name;
            l.del(name);
            system("pause");
            break;
        }
        case 3:
            system("cls");
            l.update(r);
            break;
        case 4:
            l.display();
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
