#pragma once
#include "Book.h"
#include <initializer_list>
#include <ostream>
#include <string>

const int LIBRARY_CAPACITY = 100;

class Library
{
private:
	Book *books;
	std::size_t size;
	void InitializeBooks();

public:
	Library();
	Library(std::size_t size);
	Library(std::initializer_list<Book> list) 
	{
		InitializeBooks();

		for (Book book : list)
		{
			books[size++] = book;
		}
	};
	Library(const Library& orig);
	Library(Library&& orig);
	Library& operator=(const Library& right);
	Library& operator=(Library&& right);
	Book& operator[](std::size_t index) 
	{
		return books[index];
	};
	const Book& operator[](std::size_t index) const 
	{
		return books[index];
	};
	std::size_t GetSize() const;
	~Library();
};

std::ostream& operator<<(std::ostream& out, const Library& library);