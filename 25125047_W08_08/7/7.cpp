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

void shuffleMerge(Node* h1, Node* h2) {
    Node* p1 = h1;
    Node* p2 = h2;
    Node* p1_next = nullptr;
    Node* p2_next = nullptr;

 
    while (p1 != nullptr && p2 != nullptr) {
        p1_next = p1->pNext;
        p2_next = p2->pNext;

        p1->pNext = p2;

    
        if (p1_next == nullptr) {
            p2->pNext = p2_next;
            break; 
        }
        else {
            p2->pNext = p1_next;
        }

        p1 = p1_next;
        p2 = p2_next;
    }
}


void deleteList(Node*& pH) {
    while (pH != nullptr) {
        Node* temp = pH;
        pH = pH->pNext;
        delete temp;
    }
}

int main() {
    Node* list1 = nullptr;
    Node* list2 = nullptr;


    cout << "Loading data..." << endl;
    createList(list1, "W08_08_input1.txt");
    createList(list2, "W08_08_input2.txt");

    if (list1 == nullptr) {
        cout << "List 1 is empty. Result is List 2." << endl;
        displayList(list2, "W08_08_output.txt");
        return 0;
    }

  
    cout << "Merging lists..." << endl;
    shuffleMerge(list1, list2);

    displayList(list1, "W08_08_output.txt");

    deleteList(list1);

    return 0;
}
