#include <iostream>
#include <fstream>
using namespace std;


struct Node {
	int data;
	Node* pNext;
};
void createList(Node*& pH) {
	int x;
	ifstream fin("W08_01_input.txt");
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
	ofstream fout("W08_01_output.txt");
	while (pH != NULL) {
		fout << pH->data << " ";
		pH = pH->pNext;
	}
	fout.close();
}

void delete_x(Node*& pH, int x) {
	while (pH != nullptr && pH->data == x)
	{
		Node* temp = pH;
		pH = pH->pNext;
		delete temp;
	}
	Node* cur = pH;

	while (cur != nullptr && cur->pNext != nullptr) {
		if (cur->pNext->data == x) {
			Node* temp = cur->pNext;
			cur->pNext = cur->pNext->pNext;
			delete temp;
		}
		else cur = cur->pNext;
	}
}

int main() {

	Node* head = nullptr;
	createList(head);


	int x;
	cout << "Input number x you want to delete from list: "; cin >> x;

	delete_x(head, x);

	if (head != nullptr) displayList(head);


	while (head != nullptr) {
		Node* temp = head;
		head = head->pNext;
		delete temp;
	}


	return 0;
	
	
}