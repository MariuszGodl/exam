#pragma once
#include "Node.h"
class LinkedList
{
public:
    Node * head;
    Node * tail;
    int length;
    LinkedList();
    void push(char key);
    void print() const;
};