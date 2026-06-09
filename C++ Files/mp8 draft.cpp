#include <iostream>
#include <stdlib.h>
#include <iomanip>
#define MAX 15
using namespace std;

struct Queue {
    int data[MAX];
    int fron;
    int rear;
    int coun;
};

class ADTList {
private:
    Queue Q;
    bool isEmpty();
    bool isFull();
public:
    void makeNull();
    void enqueue(int x);
    void dequeue();
    void display();
};

void ADTList :: makeNull() {
    Q.fron = 0;
    Q.rear = -1;
    Q.coun = 0;
}

void ADTList :: enqueue(int x) {
    if (isFull()) {
        cout << "Queue Overflow" << endl;
        return;
    }
    Q.rear = (Q.rear + 1) % MAX;
    Q.data[Q.rear] = x;
    Q.coun++;
    cout << "Successfully Added" << endl;
    return;
}

void ADTList :: dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }

    Q.fron = (Q.fron + 1) % MAX;
    Q.coun--;
    cout << "Successfully Deleted" << endl;
}

void ADTList :: display() {
    system("cls");
    cout << "The Queue Contains:" << endl;
    int index = Q.fron;
    for (int i = 0; i < Q.coun; i++) {
        cout << i + 1 << ".) " << Q.data[index] << endl;
        index = (index + 1) % MAX;
    }
    system("pause");
}

bool ADTList :: isEmpty() {
    return Q.coun == 0;
}

bool ADTList :: isFull() {
    return Q.coun == MAX;
}

int menu() {
    system("cls");
    int s;
    cout << "Menu" << endl;
    cout << "1. Enqueue Number" << endl;
    cout << "2. Dequeue Numeber" << endl;
    cout << "3. Display Number" << endl;
    cout << "4. Exit" << endl;
    cout << "Input 1 - 4: ";
    cin >> s;
    return s;
}

int main() {
    int x;
    ADTList Q;
    Q.makeNull();

    while (true) {
        switch (menu()) {
        case 1:
            system("cls");
            cout << "Input Number: ";
            cin >> x;
            Q.enqueue(x);
            system("pause");
            break;
        case 2:
            system("cls");
            Q.dequeue();
            system("pause");
            break;
        case 3:
            Q.display();
            break;
        case 4:
            exit(0);
        default:
            cout << "Invalid Number" << endl;
            system("pause");
            break;
        }
    }

    return 0;
}
