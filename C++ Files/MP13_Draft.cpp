#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

void countFrequency(const string filename){
    int charArray[256] = {0};
    char ch;

    ifstream fp(filename);
    if (!fp){
        cout << "File Error.\n";
        system ("pause");
    }
    while (fp.get(ch)){
        charArray[ch]++;
    }
fp.close();

//display Frequencies
for (int i = 0; i<256; i++)
    if (charArray[i]>0){
        cout << i << ":" << char(i) << ":" << charArray[i] << endl;
}

}

int main (){

ofstream file ("CountFrequency.cpp");

if (!file){
    cout << "File Failed\n";
    return 1;
}
file << "Hello World" << endl;
file << "My Name is Mary Ruth Cathryn B. Suello" << endl;

file.close();
cout << "File created successfully" << endl;

countFrequency("CountFrequency.cpp");
return 0;
}
