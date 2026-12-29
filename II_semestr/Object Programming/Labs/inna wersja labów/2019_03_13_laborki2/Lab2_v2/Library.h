#pragma once
#include "Book.h"

const int ilosc_ksiazek = 999;

class Library
{
private:
	Book *books;
	std::size_t size;

	void InitializeBooks()
	{
		books = new Book[ilosc_ksiazek];
		size = 0;
	}
public:
	Library()//konstruktor bezparametrowy
	{
		InitializeBooks();
	}

	Library(std::size_t size)
	{
		InitializeBooks();
		this->size = size;
	}

	Library(std::initializer_list<Book> list)//z lista inicjalizacyjna
	{
		InitializeBooks();

		for (Book book : list)
		{
			books[size++] = book;
		}
	}

	Library(const Library& orig)//konstruktor kopiuj¹cy
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = orig.books[size];
		}
	}

	Library(Library&& orig)//konstruktor przenosz¹cy
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = std::move(orig.books[size]);
		}
	}

	Library& operator=(const Library& right)//kopiuj¹cy operator przypisania
	{
		std::swap(books, ((Library&)right).books);
		std::swap(size, ((Library&)right).size);

		return *this;
	}

	Library& operator=(Library&& right)//przenosz¹cy operator przypisania,
	{
		books = std::move(right.books);
		size = std::move(right.size);
		right.books = nullptr;
		right.size = 0;

		return *this;
	}

	Book& operator[](std::size_t index)//operator
	{
		return books[index];
	}

	const Book& operator[](std::size_t index) const//wersja const operatora
	{
		return books[index];
	}

	std::size_t GetSize() const
	{
		return size;
	}

	~Library()
	{
		if (books != nullptr)
		{
			delete[] books;
		}
	}
};

std::ostream& operator<<(std::ostream& out, const Library& library)//operator << wypisania na strumieñ std::ostream.
{
	int i;

	if (library.GetSize() > 0)
	{
		out << std::endl << std::endl;

		for (i = 0; i < library.GetSize(); i++)
		{
			out << library[i] << std::endl;
		}
		return out << std::endl;
	}

	return out << "Brak ksiazek w bibliotece";
}

