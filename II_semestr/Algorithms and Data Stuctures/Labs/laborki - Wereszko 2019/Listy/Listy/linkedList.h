#pragma once
#include "Node.h"

class linkedList
{
	Node *head;
	Node *last;
	int size;
public:
	void Insert(int,int);
	void Delete(int);
	int Get(int) const;
	linkedList();
	~linkedList();
};

