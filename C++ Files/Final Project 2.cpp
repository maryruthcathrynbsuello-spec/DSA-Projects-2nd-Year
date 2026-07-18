#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

string codes[256];

struct TNode{
    char ch;
    int freq;
    TNode *left, *right;
    TNode (char c, int f) : ch(c), freq(f), left(NULL), right(NULL){}

};

struct Node{
    TNode *data;
    Node *next;
    Node(TNode *d) : data(d), next(NULL) {}
};


class Queue{
private:
    Node *fron;
public:
    Queue() : fron(NULL){}
    void enqueue(TNode *tnode);
    void dequeue();
    void countFrequency(const string filename);
    void generateCode(TNode *root, string code);
    TNode *huffmanTree();
    TNode *prepFunc(const string filename);
};

void Queue :: enqueue(TNode *tnode){
    Node *newNode = new Node(tnode);
    if(fron == NULL){
        fron = newNode;
        return;
    }
    if(tnode->freq < fron->data->freq){
        newNode->next = fron;
        fron = newNode;
        return;
    }
    Node *p = fron;
    while(p->next != NULL && p->next->data->freq <= tnode->freq){
        p = p->next;
    }
    newNode->next = p->next;
    p->next = newNode;
}

void Queue :: dequeue(){
    if (fron == NULL)
        return;
    Node *p = fron;
    fron = fron ->next;
    delete p;
}

TNode* Queue::prepFunc(const string filename){
    countFrequency(filename);
    TNode *root = huffmanTree();
    generateCode(root, "");
    return root;
}

void Queue::countFrequency(const string filename){
    while(fron != NULL){
        dequeue();
    }
    int charArray[256] = {0};
    char ch;
    ifstream fp(filename);
    if(!fp){
        cout << "File Error."<< endl;
        system("pause");
        return;
    }
    while(fp.get(ch)){
        int index = int(ch);
        charArray[index]++;
    }
    fp.close();
    for(int i = 0; i < 256; i++){
        if(charArray[i] > 0){
            TNode *tnode = new TNode(char(i), charArray[i]);
            enqueue(tnode);
        }
    }
}

TNode *Queue :: huffmanTree(){
    while (fron && fron ->next){
        TNode *left = fron->data;
        dequeue();
        TNode *right = fron->data;
        dequeue();
        TNode *parent = new TNode ('*', left->freq + right ->freq);
        parent->left = left;
        parent->right = right;
        enqueue(parent);
    }
    return fron ? fron->data : NULL;
}

void Queue :: generateCode(TNode *root, string code){
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL &&root->ch != '*'){
        codes[root->ch] = code;
        cout << root->ch << " : " << code << endl;
    }
    generateCode(root->left, code + "0");
    generateCode(root->right, code + "1");
}

void compressFile(const string inFile, const string outFile){
    ifstream fin(inFile);
    ofstream fout(outFile);
    if(!fin || !fout){
        cout << "File Error!" << endl;
        return;
    }
    char b = 0;
    int bitCount = 0;
    char ch;
    while(fin.get(ch)){
        string code = codes[(int)ch];
        for(int i=0;i<code.length();i++){
            b = b * 2 + (code[i]-'0');
            bitCount++;
            if(bitCount == 8){
                fout.put(b);
                b = 0;
                bitCount = 0;
            }
        }
    }
    if(bitCount > 0){
        for(int i=bitCount;i<8;i++)
            b = b * 2;
        fout.put(b);
    }
    fin.close();
    fout.close();
    cout << "Compression done!" << endl;
}

void decompressFile(const string inFile, const string outFile, TNode* root, int orgSize){
    ifstream fin(inFile);
    ofstream fout(outFile);
    if(!fin || !fout){
        cout << "File Error!" << endl;
        return;
    }
    TNode* cur = root;
    char b;
    int siz = 0;
    while(fin.get(b) && siz < orgSize){
        for(int i=7;i>=0 && siz < orgSize;i--){
            int bit = (b >> i) & 1;
            if(bit == 0) cur = cur->left;
            else cur = cur->right;
            if(!cur->left && !cur->right){
                fout.put(cur->ch);
                cur = root;
                siz++;
            }
        }
    }
    fin.close();
    fout.close();
    cout << "Decompression done!" << endl;
}

int menu(){
    int s;
    system ("cls");
    cout << "==MENU==" << endl;
    cout << "1. Compress File" << endl;
    cout << "2. Decompress File" << endl;
    cout << "3. Exit" << endl;
    cout << "Input Select [1-3]: ";
    cin >> s;
    return s;
}

int main (){
    Queue q;
    string x;
    TNode *root = NULL;
    int orgsize;
    while(true) {
        switch(menu()) {
        case 1:
            system ("cls");{
            string inputFile, outFile;
            cout << "Enter INPUT file to compress: ";
            cin >> inputFile;
            root = q.prepFunc(inputFile);
            orgsize = 0;
            char t;
            ifstream f(inputFile);
            while(f.get(t)){
                orgsize++;
            }
            f.close();
            cout << "Enter OUTPUT compressed filename: ";
            cin >> outFile;
            compressFile(inputFile, outFile);
            system("pause");
            }
            break;
        case 2:
            system ("cls");
            {
            if(!root){
                cout << "You must compress first!" << endl;
                system("pause");
                break;
            }
            string inputFile, outFile;
            cout << "Enter filename that was compressed: ";
            cin >> inputFile;
            cout << "Enter name for decompressed file: ";
            cin>> outFile;
            decompressFile(inputFile, outFile, root, orgsize);
            system("pause");
            }
            break;
        case 3:
            exit(0);
        }
    }
return 0;
}
