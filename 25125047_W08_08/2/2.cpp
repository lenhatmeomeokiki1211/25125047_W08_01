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

void reverseList(Node*& pH) {
	Node* prev = nullptr;
	Node* current = pH;
	Node* next = nullptr;

	while (current != nullptr) {
		next = current->pNext;
		current->pNext = prev;
		prev = current;
		current = next;
	}
	pH = prev;
}


int main() {
	Node* head = nullptr;
	createList(head);

	if (head == nullptr) {
		cout << "List is empty." << endl;
		return 0;
	}
	reverseList(head);
	displayList(head);
	deleteList(head);
	return 0;
}