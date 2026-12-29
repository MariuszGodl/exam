#include <iostream>
using namespace std;

struct Element
{
	int data;
	struct Element* next;
	//Element* prev; 
};

Element* getElement(int data)
{
	// allocating space 
	Element* newElement = new Element();

	// inserting the required data 
	newElement->data = data;
	newElement->next = NULL;
	return newElement;
}

void Insert(Element** current, int data, int position)
{
	// Keep looping until the pos is zero 
	while (position--) {
		if (position == 0)
		{
			// adding Element at required postion 
			Element* temp = getElement(data);

			// Making the new Element to point to  
			// the old Element at the same position 
			temp->next = *current;

			// Changing the pointer of the Element previous  
			// to the old Element to point to the new Element 
			*current = temp;
		}
		else
		{
			// Assign double pointer variable to point to the  
			// pointer pointing to the address of next Element  
			current = &(*current)->next;
		}
	}
}

void Delete(int position)
{

}

void Get(struct Element* head, int index)
{
	int count = 0;
	while (head != NULL) {
		if (count == index) cout << head->data;
		count++;
		head = head->next;
	}
}

void Display(struct Element* head) {
	while (head != NULL) {
		cout << " " << head->data;
		head = head->next;
	}
}

int main()
{
	Element* head = NULL;
	head = getElement(3);
	head->next = getElement(5);
	head->next->next = getElement(8);
	head->next->next->next = getElement(10);

	char sign[1];
	int key, index;
	while (sign[0] != 'q')
	{
		cin >> sign[0];
		if (sign[0] == 'i') {
			cin >> key >> index;
			Insert(&head, key, index+1);
			Display(head);
			cout << endl;
		}
		else if (sign[0] == 'd') {
			cin >> index;
			Delete(index);
		}
		else if (sign[0] == 'g') {
			cin >> index;
			Get(head, index);
			cout << endl;
		}
	}

	system("pause");
	return 0;
}