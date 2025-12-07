#include <iostream>
#include <fstream>
using namespace std;


struct Node {
	int data;
	Node* pNext;
};
void createList(Node*& pH) {
	int x;
	ifstream fin("W08_08_input.txt");
	fin >> x;
	Node* d = new Node();
	Node* cur = d;
	while (x != 0) {
		cur->pNext = new Node();
		cur = cur->pNext;
		cur->data = x;
		cur->pNext = nullptr;
		fin >> x;
	}
	pH = d->pNext;
	delete d;
	fin.close();
}

void displayList(Node* pH) {
	ofstream fout("W08_08_output.txt");
	while (pH != NULL) {
		fout << pH->data << " ";
		pH = pH->pNext;
	}
	fout.close();
}

void deleteList(Node*& pH) {
	while (pH != nullptr) {
		Node* temp = pH;
		pH = pH->pNext;
		delete temp;
	}
}



void saveTwoLists(Node* oddHead, Node* evenHead) {
    ofstream fout("W08_08_output.txt");

    Node* temp = oddHead;
    fout << "Odd Positions: ";
    while (temp != nullptr) {
        fout << temp->data << " ";
        temp = temp->pNext;
    }
    fout << endl;

    temp = evenHead;
    fout << "Even Positions: ";
    while (temp != nullptr) {
        fout << temp->data << " ";
        temp = temp->pNext;
    }
    fout << endl;

    fout.close();
    
}

void splitList(Node* sourceHead, Node*& oddHead, Node*& evenHead) {
    if (sourceHead == nullptr) {
        oddHead = nullptr;
        evenHead = nullptr;
        return;
    }

    
    oddHead = sourceHead;           
    evenHead = sourceHead->pNext;   

    Node* odd = oddHead;
    Node* even = evenHead;

    
    while (even != nullptr && even->pNext != nullptr) {
        odd->pNext = even->pNext;
        odd = odd->pNext;
        even->pNext = odd->pNext;
        even = even->pNext;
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
    Node* head = nullptr;
    Node* oddList = nullptr;
    Node* evenList = nullptr;

    createList(head);

    splitList(head, oddList, evenList);
    saveTwoLists(oddList, evenList);

    deleteList(oddList);
    deleteList(evenList);

    return 0;
}