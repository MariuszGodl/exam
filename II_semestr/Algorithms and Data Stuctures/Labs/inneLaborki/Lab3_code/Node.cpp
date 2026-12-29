#include "Node.h"

Node::Node() = default;
Node::Node(char key)
{
    this->key = key;
    next = nullptr;
}
