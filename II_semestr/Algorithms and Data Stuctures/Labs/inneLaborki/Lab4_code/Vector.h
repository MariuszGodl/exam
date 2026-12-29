#define INITIAL_USAGE 10;

class Vector
{
private:
	int usage;
public:
	int size = 0;
	int * array;
	Vector();
	void push_back(int number);
	void pop_back();
	~Vector();
};

