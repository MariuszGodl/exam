#include "linkedList.h"

void linkedList::Insert(int k, int i) {
	Node *temp = new Node(k); //tworzymy nowy "bloczek", wêze³
	if (size == 0) {
		head = temp;
		last = temp;
		
	}
	else if (size == i) {
		last->next = temp;
		last = temp;
	}
	else if (i==0) {
		temp->next = head;
		head = temp;
	}
	else {
		Node *prev = head; //poprzedni wêze³
		for (int j = 1; j < i; j++) {
			prev = prev->next; 
		}
		temp->next = prev->next;
		prev->next = temp;
	}
	size++;
}

int linkedList::Get(int i) const{
	if (i == size - 1) return last->key;
	Node *last_node = head;
	for (int m = 0; m < i; m++) {
		last_node = last_node->next;
	}
	return last_node->key;
}

void linkedList::Delete(int i) {
	if (size == 1) {
		delete head;
		head=0; //head=nullptr; to samo
		last = 0;
	}
	else if (i == 0) {
		Node *tmp = head; //tymczasowy
		head = tmp->next;
		delete tmp;
	}
	else {
		Node *prev = head;
		for (int j = 1; j < i; j++) {
			prev = prev->next;
		}
		Node *current_node = prev->next;
		prev->next = current_node->next;
		delete current_node;
		if (i == size - 1) {
			last = prev;
		}
	}
	size--;
}


linkedList::linkedList():head(0), last(0), size(0) //przypisanie head=0; last=0; size=0
{

}


linkedList::~linkedList()
{
	for (int i = 0; i < size; i++) {
		Delete(0);
	}
}
