#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* pNext;
};


void createList(Node*& pH, string filename) {
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        return;
    }

    Node* d = new Node();
    Node* cur = d;
    int x;

    while (fin >> x) {
        cur->pNext = new Node();
        cur = cur->pNext;
        cur->data = x;
        cur->pNext = nullptr;
    }

    pH = d->pNext;
    delete d;
    fin.close();
}


void displayList(Node* pH, string filename) {
    ofstream fout(filename);
    Node* temp = pH;
    while (temp != NULL) {
        fout << temp->data << " ";
        temp = temp->pNext;
    }
    fout.close();
    cout << "List saved to " << filename << endl;
}

void concatenateLists(Node*& left, Node* right) {
   
    if (left == nullptr) {
        left = right;
        return;
    }

    Node* temp = left;
    while (temp->pNext != nullptr) {
        temp = temp->pNext;
    }

    temp->pNext = right;
}
void deleteList(Node*& pH) {
    while (pH != nullptr) {
        Node* temp = pH;
        pH = pH->pNext;
        delete temp;
    }
}

int main() {
    Node* leftList = nullptr;
    Node* rightList = nullptr;


    cout << "Loading data..." << endl;
    createList(leftList, "W08_08_input1.txt");
    createList(rightList, "W08_08_input2.txt");

   
    concatenateLists(leftList, rightList);

    displayList(leftList, "W08_08_output.txt");


    deleteList(leftList);

    return 0;
}