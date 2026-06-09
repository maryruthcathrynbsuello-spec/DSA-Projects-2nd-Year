#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int add(){
    int ans;
    int num1, num2;
    srand(time(0));

    for (int i = 1; i <= 5; i++){
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;
    cout << i << ".)" <<num1 << " + " << num2 << " = ";
    cin >> ans;
    if (ans == num1 + num2) {
        cout << "Correct Answer!" << endl;
    } else{
        cout << "Wrong Answer" << endl;
    }
    }
    system ("pause");

    return ans;
}
void subt(){
    int ans;
    int num1, num2;

    for (int i = 1; i <= 5; i++){
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;
    if(num1 < num2)swap (num1, num2);

    cout << i << ".) " <<  num1 << " - " << num2 << " = ";
    cin >> ans;
    if (ans == num1 - num2){
        cout << "Correct Answer" << endl;
    } else {
        cout << "Wrong Answer" << endl;
        }
    }


}
int mult(){
    int ans;
    int num1, num2;


        for (int i = 1; i <= 5; i++){
        num1 = rand() % 10 + 1;
        num2 = rand() % 10 + 1;

        cout << i << ".) " <<num1 << " * " << num2 << " = ";
        cin >> ans;
        if (ans == num1 * num2){
            cout << "Correct Answer!" << endl;
        } else {
            cout << "Wrong Andwer" << endl;
        }
        }

    return ans;



}
void division(){
    float ans;
    int num1, num2;

    for (int i = 1; i <= 5; i++){
    num1 = rand() % 100 + 1;
    num2 = rand() % 10 + 1;
    if (num1 < num2) swap (num1,num2);
    if (num1 == 0 && num2 == 0){
        return;
    }

    cout << i << ".)" <<num1 << " / " << num2 << " = ";
    cin >> ans;

    if (ans == num1 / num2){
        cout << "Correct Answer!" << endl;
    } else {
        cout << "Wrong Answer" << endl;
    }
    }
}
int menu(){
    int c;
    cout << "1. Addition" << endl;
    cout << "2. Subtraction" << endl;
    cout << "3. Multiplication" << endl;
    cout << "4. Division" << endl;
    cout << "5. Exit" << endl;
    cout << "Choose Level [1-5]: ";
    cin >> c;
    return c;

}


int main (){

    while (true){
        system ("cls");
        switch (menu()){
        case 1:
            system ("cls");
            add();
            break;
        case 2:
            system ("cls");
            subt();
            break;
        case 3:
            system ("cls");
            mult();
            break;
        case 4:
            system ("cls");
            division();
            break;
        case 5:
            exit(0);
        default:
            cout << "Invalid Input" << endl;
        }
    }

return 0;
}
