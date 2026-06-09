#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#define MAX 15

using namespace std;

struct List{
    string name;
    int age;
};

struct Stack{
    List S [MAX];
    int top;
};

class ADTList{
private:
    Stack S;
    bool isfull();
    bool isempty();
public:
    void makenull();
    void push(List x);
    void pop();
    void display();
    void save();
    void load();
};

void ADTList::save(){
    ofstream file ("List_Rec.txt");
    if (!file){
        return;
    }
    for (int i = S.top; i < MAX; i++) {
        file << S.S[i].name << "," << S.S[i].age << "\n";
    }
    file.close();
}

void ADTList::load(){
    ifstream file ("List_Rec.txt");
    if (!file){
        save();
        return;
    }
    string line;
    List r;
    while (getline (file, line)){
        if (line.empty()){
            continue;
        }
        stringstream ss(line);
        string age;
        getline(ss, r.name, ',');
        getline(ss, age, ',');
        r.age = stoi(age);
        push(r);
    }
    file.close();

}

bool ADTList::isfull(){
    return (S.top == 0);
}

bool ADTList::isempty(){
    return (S.top == MAX);
}

void ADTList::makenull(){
    S.top = MAX;
}

void ADTList::push(List x){
    if (isfull()){
        cout <<"stack overflow" << endl;
        system ("pause");
    } else {
        S.top--;
        S.S[S.top] = x;
    }
}

void ADTList::pop(){
    if(isempty()){
        cout <<"List is Empty" << endl;
        system ("pause");
    } else {
        S.top++;
        cout << "Popped Successfully" << endl;
    }
}

void ADTList::display(){
    int i;
    int j = 1;

    system ("cls");
    cout << "Stack Contains"<< endl;
    for (i= S.top; i<MAX; i++){
        cout<< j <<".)" << S.S[i].name << setw(10) << S.S[i].age << endl;
        j++;
    }
}

int mainMenu(){
    int s;
    cout << "1.) Push" << endl;
    cout << "2.) Pop" << endl;
    cout << "3.) Display" << endl;
    cout << "4.) Exit" << endl;
    cout << "Select [1-4]" << endl;
    cin >> s;

    return s;

}

int main (){
    ADTList L;
    L.makenull();
    L.load();
    List x;

    while (true){
        switch (mainMenu()){
        case 1:
            system ("cls");
            cout << "Enter name: ";
            cin >> x.name;
            cout << "Enter age: ";
            cin>> x.age;
            L.push(x);
            L.save();
            system ("cls");
            break;
        case 2:
            system ("cls");
            L.pop();
            L.save();
            system ("pause");
            break;
        case 3:
            system ("cls");
            L.display();
            system ("pause");
            system ("cls");
            break;
        case 4:
            exit(0);
        default:
            cout <<"INVALID INPUT" << endl;
            system ("pause");
            break;
        }
    }
return 0;
}
