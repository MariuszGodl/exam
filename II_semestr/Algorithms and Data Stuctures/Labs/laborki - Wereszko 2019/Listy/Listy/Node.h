#pragma once

class Node {

public:
	int key;
	Node *next;
	
	explicit Node(int k):key(k), next(0) {}

};

