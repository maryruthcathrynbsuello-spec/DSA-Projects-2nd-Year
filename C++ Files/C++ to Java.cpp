#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {

    int numTo;
    int num;
    srand(time(0));

    numTo = rand() % 10 + 1;

    // Keep asking until valid
    do {
        cout << "Guess the number (1-10): ";
        cin >> num;

        if (num < 1 || num > 10) {
            cout << "Invalid! Please enter 1-10 only.\n";
        }

    } while (num < 1 || num > 10);

    // Now check the guess
    if (num == numTo) {
        cout << "Correct" << endl;
    } else if (num > numTo) {
        cout << "Too high" << endl;
    } else {
        cout << "Too low" << endl;
    }

    return 0;
}
