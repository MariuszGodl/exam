#include <iostream>
#include "LinkedList.h"

LinkedList::LinkedList()
{
    head = nullptr;
    tail = nullptr;
    length = 0;
}

void LinkedList::push(char key)
{
    Node * temp = new Node(key);
    if (head == nullptr)
    {
        head = temp;
        tail = temp;
    }
    else
    {
        tail->next = temp;
        tail = temp;
    }
    this->length++;
}
void LinkedList::print() const
{
    Node * temp = head;
    for (int i = 0; i < length; i++)
    {
        std::cout << temp->key;
        temp = temp->next;
    }
}
