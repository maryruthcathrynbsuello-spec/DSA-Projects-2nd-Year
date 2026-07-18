#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>
#include <sstream>
#define v 120
#define FILENAME "D:/usb_card.txt"
#define DATABASE "data_base.txt"

using namespace std;

struct Account{
    string name;
    string passcode;
    int fundTransfer;
    float balance;
    Account() : fundTransfer(0) {}
};

struct Link {
    Account data;
    Link *next;
    Link(Account x) : data(x){}
};

class ATM {
    private:
        Account card;
        Link *head;
        Link* locate(string nm);
        void addsaFile(Account x);
        void save();
        void createFile();
        string encrypt (string p);
        string decrypt (string p);
        string addPass();
    public:
        void makeNull(){
            head = NULL;
        }
        void loaddata();
        void loadcard();
        void start();
        bool enterPass();
        bool isEmpty();
        void deposit(int amount);
        void withdraw();
        void fundTrans();
        void forTransfer();
        void changePass();
        void entNamePass();
        int atmMenu();
        bool logInMenu();
        bool readCard();
};

void ATM::save(){
    ofstream cardfout(FILENAME);
    if(cardfout){
        cardfout << card.name << endl << encrypt(card.passcode) << endl << card.balance;
        cardfout.close();
    }

    ofstream datafout(DATABASE);
    if(datafout){
        Link *p = head;
        while(p!=NULL){
            datafout << p->data.name << "," << encrypt(p->data.passcode) << "," << p->data.balance << "," <<p->data.fundTransfer << endl;
            p = p->next;
        }
        datafout.close();
    }
}

void ATM::loaddata(){
    ifstream fin(DATABASE);
    string line;
    if(!fin){
        cout <<"there's no record in the file"<<endl;
        system("pause");
        system("cls");
        return;
    }
    while (getline(fin, line)){
        if (line.empty()){
            continue;
        }
        stringstream ss(line);
        string bal, trans;
        getline(ss, card.name, ',');
        getline(ss, card.passcode, ',');
        getline(ss, bal, ',');
        getline(ss, trans, ',');
        card.passcode = decrypt(card.passcode);
        card.balance = stof(bal);
        card.fundTransfer = stoi(trans);
        addsaFile(card);
    }
    fin.close();
}

void ATM::loadcard(){
    ifstream fin(FILENAME);
    if(fin){
        getline(fin, card.name);
        getline(fin, card.passcode);
        fin >> card.balance;
        fin.close();
        card.passcode = decrypt(card.passcode);
        forTransfer();
    }
}

Link* ATM::locate(string nm){
    Link *p = head;

    while (p!=NULL){
        if (p->data.name != nm){
            p = p->next;
        } else {
            return p;
        }
    }
    return NULL;
}

void ATM::fundTrans(){
    float amount;
    string nAme;
    cout << "Enter Account to transfer: ";
    cin >> nAme;
    Link *receiver = locate(nAme);
    if (receiver == NULL){
        cout << "Account not found" << endl;
        system("pause");
        return;
    }
    cout << "Enter Amount to transfer: ";
    cin >> amount;
    if (amount <= 0){
        cout << "Invalid amount!" << endl;
        system("pause");
        return;
    }
    if (amount <= card.balance){
        Link *sender = head;
        while (sender != NULL && sender->data.name != card.name){
            sender = sender->next;
        }
        if (sender == NULL){
            cout << "Error: sender not found in database!" << endl;
            system("pause");
            return;
        }
        sender->data.balance -= amount;
        receiver->data.balance += amount;
        card.balance = sender->data.balance;
        cout << "Transfer Successful!" << endl;
        cout << "New Balance: " << card.balance << endl;
    }
    else {
        cout << "Insufficient Balance" << endl;
    }
    save();
    system("pause");
}

void ATM::forTransfer(){
    Link *p = head;
    while(p!=NULL && p->data.name != card.name){
        p = p->next;
    }
    if(p == NULL){
        return;
    }
    if(p->data.fundTransfer == 0){
        return;
    }
    card.balance += p->data.fundTransfer;
    p->data.fundTransfer = 0;
    save();
}

void ATM::changePass(){
    string newPass;
    string confirmPass;

    cout << "Name:"<< card.name << endl;
    cout << "Enter new PIN: ";
    newPass = addPass();
    cout << "Confirm PIN: ";
    confirmPass = addPass();

     if (confirmPass != newPass){
        cout << "Wrong PIN" << endl;
        return;
     }

    card.passcode = newPass;
    cout << "Changed PIN successfully" << endl;
    Link *p = head;
    system ("pause");
    while (p!=NULL && p->data.name != card.name){
        p = p->next;
    }
    if (p!=NULL){
        p->data.passcode = newPass;
    }
     save();
}

void ATM::deposit(int amount){
    Link *p = head;
    system("cls");
    if(amount <= 0){
        cout << "Invalid amount!" << endl;
        system("pause");
        return;
    }
    while(p!=NULL && p->data.name != card.name){
        p = p->next;
    }
    if (p != NULL){
        p->data.balance += amount;
        card.balance = p->data.balance;
        cout << "Deposit Successful!" << endl;
        cout << endl <<"New Balance: " << card.balance << endl<< endl;
    }
    save();
    system("pause");
    system("cls");
}

void ATM::withdraw(){
    int amount;
    int newAmount = 0;
    Link *p=head;
    cout << "Current Balance: " << card.balance << endl;
    cout << endl << "Enter amount to be withdraw: ";
    cin >> amount;
    if (amount <= 0){
        cout << endl <<"Invalid Amount!" << endl;
        system("pause");
        return;
    }
    if(amount > card.balance){
        cout << endl <<"Insufficient Balance!"<<endl;
        system("pause");
        return;
    }
    while(p!=NULL && p->data.name != card.name){
        p = p->next;
    }
    if(p!=NULL){
        newAmount = p->data.balance - amount;
        p->data.balance = newAmount;
        card.balance = p->data.balance;
        cout << "Withdraw Successful!" << endl;
        cout << endl <<"New Balance: " << card.balance << endl;
    } else {
        cout << "Error!" << endl;
    }
    save();
    system("pause");
    system("cls");
}


string ATM::encrypt(string p){
    int i;
    for (i=0; i < p.size(); i++){
        p[i] = p[i] + v;
    }
    return p;
}

string ATM::decrypt(string p){
    int i;
    for (i=0; i < p.size(); i++){
        p[i] = p[i] - v;
    }
    return p;
}

string ATM::addPass(){
    string passcode;
    char ch;
    while ((ch = getch()) != '\r'){
        if (ch >= '0' && ch <= '9'){
            passcode += ch;
            cout<<"*";
        } else if (ch == '\b'){
            if (!passcode.empty()){
                cout << "\b \b";
                passcode.pop_back();
            }
        }
    }
    cout << endl;
    return passcode;
}

void ATM::addsaFile(Account x){
    Link *p, *q, *newNode;
    p = q = head;
    newNode = new Link(x);
    while(p!=NULL){
        q = p;
        p = p->next;
    }
    if (p == head){
        head = newNode;
    } else{
        q->next = newNode;
    }
    newNode->next = p;
}

void ATM::entNamePass(){
    system("cls");
    cout << "Enter Name: ";
    cin >> card.name;
    cout << "Enter PIN: ";
    card.passcode = addPass();
    card.balance = 10000.00;
    addsaFile(card);
    save();
    system("pause");
    system("cls");
}

bool ATM::enterPass(){
    string n;
    cout<< "Hi " << card.name << " !" << endl;
    cout<< "Enter PIN: ";
    n = addPass();
    if (n == card.passcode){
        cout << "Logged In Successfully" << endl;
        system ("pause");
        return true;
    } else {
        cout << "Wrong PIN!" << endl;
        system ("pause");
        return false;
    }
}

void ATM::start(){
    system("cls");
    if (isEmpty()){
        cout << "No account found, Please Create First!" << endl;
        system("pause");
        system("cls");
        entNamePass();
    } else{
        cout << "Account found!" << endl;
        system("pause");
        system("cls");
    }
}

bool ATM::isEmpty() {
    ifstream file(FILENAME);
    string line;
    if (!file.is_open()) {
        return true;
    }
    getline(file, line);
    file.close();
    if (line.empty()) {
        return true;
    } else {
        loadcard();
        return false;
    }
}

void ATM::createFile() {
    ifstream test(FILENAME);
    if (test) {
        test.close();
        return;
    }
    ofstream drive(FILENAME);
    if (!drive) {
        return;
    }
    drive.close();
}
bool ATM::readCard(){
    createFile();
    ifstream drive(FILENAME);
        if (drive.is_open()){
            drive.close();
            return true;
        }
        return false;
}

int ATM::atmMenu(){
    int s;
    system("cls");
    cout << "Welcome " << card.name << endl;
    cout << "Balance: " << card.balance << endl;
    cout << "--------------------------------------" << endl;
    cout << "1.) Withdraw" << endl;
    cout << "2.) Deposit" << endl;
    cout << "3.) Fund Transfer" << endl;
    cout << "4.) Change Pin Code" << endl;
    cout << "5.) Exit" << endl;
    cout << "Select [1-5]: ";
    cin >> s;
    system("cls");
    return s;
}

int main (){
    int amount;
    ATM x;
    x.makeNull();
    while(true){
        if(!x.readCard()){
            system ("cls");
            cout << "Insert card..." << endl;
            Sleep(100);
            continue;
        }
        x.loaddata();
        x.start();
        system ("cls");
        cout << "Log In..."<< endl;
        Sleep (1000);
        if (!x.enterPass()){
            return 0;
        }
        while (true){
        switch(x.atmMenu()){
            case 1:
                system("cls");
                x.withdraw();
                break;
            case 2:
                system("cls");
                cout << "Enter amount to be deposit: ";
                cin >> amount;
                x.deposit(amount);
                break;
            case 3:
                system ("cls");
                x.fundTrans();
                break;
            case 4:
                system ("cls");
                x.changePass();
                system("pause");
                break;
            case 5:
                exit(0);
            default:
                cout << "Invalid Selection" << endl;
                break;
            }
        }
    }
    return 0;
}
