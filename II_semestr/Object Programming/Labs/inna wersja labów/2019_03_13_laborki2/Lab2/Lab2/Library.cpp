#pragma once
#include "Book.h"
#include <ostream>
#include <string>
#include "Library.h"
#include <initializer_list>

void Library::InitializeBooks()
	{
		books = new Book[LIBRARY_CAPACITY];
		size = 0;
	}
Library::Library()
	{
		InitializeBooks();
	}

Library::Library(std::size_t size)
	{
		InitializeBooks();
		this->size = size;
	}

Library::Library(const Library& orig)
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = orig.books[size];
		}
	}

Library::Library(Library&& orig)
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = std::move(orig.books[size]);
		}
	}

Library& Library::operator=(const Library& right)
	{
		std::swap(books, ((Library&)right).books);
		std::swap(size, ((Library&)right).size);

		return *this;
	}

Library& Library::operator=(Library&& right)
	{
		books = std::move(right.books);
		size = std::move(right.size);
		right.books = nullptr;
		right.size = 0;

		return *this;
	}

std::size_t Library::GetSize() const
{
	return size;
};

Library::~Library()
	{
		if (books != nullptr)
		{
			delete[] books;
		}
	}

std::ostream& operator<<(std::ostream& out, const Library& library)
{
	int i;

	if (library.GetSize() > 0)
	{
		out << "---------- LIBRARY ------------" << std::endl << std::endl;

		for (i = 0; i < library.GetSize(); i++)
		{
			out << library[i] << std::endl;
		}
		return out << std::endl;
	}

	return out << "Pusta biblioteka!";
}