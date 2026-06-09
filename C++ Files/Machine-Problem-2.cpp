#include <iostream>
#define MAX 15

using namespace std;

struct Record {
    string name;
    int age;
};

struct LIST {
    Record data[MAX];
    int last;
    LIST() : last(-1){};
};

class ADTlist {
private:
    int locate(string x);
    bool isFull();
    bool isEmpty();
public:
    LIST l;
    void add(string x, int y);
    void del(string x);
    void display();
};

void ADTlist :: add(string x, int y) {
    if (isFull()){
        cout << "The list is full" << endl;
    } else {
        if (locate(x)!= -1) {
            cout << "The number is already in the list" << endl;
        } else {
            l.last++;
            l.data[l.last].name = x;
            l.data[l.last].age = y;
            cout << "Added to the list" << endl;
        }
    }
    return;
}
void ADTlist :: del(string x) {
    if (isEmpty()) {
        cout << "The List is empty" << endl;
    } else {
        int p = locate(x);
        if (p != -1) {
            for (int i = p; i < l.last; i++) {
                l.data[i] = l.data[i + 1];
            }
            l.last--;
            cout << "Deleted from the list" << endl;
        } else {
            cout  << "Not found" << endl;
        }
    }
    return;
}
void ADTlist :: display() {
    system("cls");
    cout << "====List====" << endl;
    cout << "NAME" << "     " << "AGE" << "     " << "REMARKS" << endl;
    for (int i = 0; i <= l.last; i++) {
        string remarks = "ADULT";
        if (l.data[i].age < 18) {
            remarks = "MINOR";
        }
        cout << i+1 << ".)" << l.data[i].name << "     " << l.data[i].age << "     " << remarks <<  endl;
    }
    system("pause");

    return;
}

int ADTlist :: locate(string x) {
    for (int i = 0; i <= l.last; i++) {
        if (l.data[i].name == x){
            return i;
        }
    }
    return -1;
}

bool ADTlist :: isEmpty(){
    if (l.last == -1) {
        return true;
    } else {
        return false;
    }
    //return l.last == -1; you can also use this syntax para mas short
}
bool ADTlist :: isFull(){
    if (l.last == MAX - 1) {
        return true;
    } else {
        return false;
    }
    //return l.last == MAX - 1; you can also use this+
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
    ADTlist l;
    string x;
    int y;
    while(true) {
        system("cls");
        switch(mainMenu()) {
        case 1:
            system("cls");
            cout << "Input a Name: ";
            cin >> x;
            cout << "Input Age: ";
            cin >> y;
            l.add(x, y);
            system("pause");
            break;
        case 2:
            system("cls");
            cout << "Input a Name: ";
            cin >> x;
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
