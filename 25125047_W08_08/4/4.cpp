#include <iostream>
#include <fstream>
using namespace std;
int k;


struct Node {
	int data;
	Node* pNext;
};
void createList(Node*& pH) {
	int x;
	ifstream fin("W08_08_input.txt");
	
	fin >> k;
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

void insertSorted(Node*& pH, int valueToInsert) {
	
	Node* newNode = new Node();
	newNode->data = valueToInsert;
	newNode->pNext = nullptr;

	
	if (pH == nullptr || pH->data >= valueToInsert) {
		newNode->pNext = pH;
		pH = newNode; 
		return;
	}

	Node* current = pH;
	while (current->pNext != nullptr && current->pNext->data < valueToInsert) {
		current = current->pNext;
	}

	newNode->pNext = current->pNext;
	current->pNext = newNode;
}

int main() {
	Node* head = nullptr;
	createList(head);
	

	if (head == nullptr) {
		cout << "List is empty." << endl;
		return 0;
	}

	insertSorted(head, k);
	displayList(head);
	deleteList(head);
	return 0;
}