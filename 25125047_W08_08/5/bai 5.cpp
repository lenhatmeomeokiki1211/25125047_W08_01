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

Node* createOut(Node* inHead) {
	if (inHead == nullptr) return nullptr;

	Node* outHead = nullptr; 
	Node* outTail = nullptr; 

	Node* currIn = inHead;   
	int runningSum = 0;      

	while (currIn != nullptr) {
		
		runningSum += currIn->data;

		
		Node* newNode = new Node();
		newNode->data = runningSum;
		newNode->pNext = nullptr;

		
		if (outHead == nullptr) {
			
			outHead = newNode;
			outTail = newNode;
		}
		else {
			
			outTail->pNext = newNode;
			outTail = newNode;
		}

		
		currIn = currIn->pNext;
	}

	return outHead;
}


void deleteList(Node*& pH) {
	while (pH != nullptr) {
		Node* temp = pH;
		pH = pH->pNext;
		delete temp;
	}
}

int main() {
	Node* inhead = nullptr;
	Node* outhead = nullptr;
	createList(inhead);

	outhead = createOut(inhead);
	displayList(outhead);

	deleteList(inhead);
	deleteList(outhead);
	return 0;
}