#include "Book.h"

const int LIBRARY_CAPACITY = 100;

class Library
{
private:
	Book *books;
	std::size_t size;

	void InitializeBooks()
	{
		books = new Book[LIBRARY_CAPACITY];
		size = 0;
	}
public:
	Library()
	{
		InitializeBooks();
	}

	Library(std::size_t size)
	{
		InitializeBooks();
		this->size = size;
	}

	Library(std::initializer_list<Book> list)
	{
		InitializeBooks();

		for (Book book : list)
		{
			books[size++] = book;
		}
	}

	Library(const Library& orig)
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = orig.books[size];
		}
	}

	Library(Library&& orig)
	{
		InitializeBooks();

		for (size = 0; size < orig.size; size++)
		{
			books[size] = std::move(orig.books[size]);
		}
	}

	Library& operator=(const Library& right)
	{
		std::swap(books, ((Library&)right).books);
		std::swap(size, ((Library&)right).size);

		return *this;
	}

	Library& operator=(Library&& right)
	{
		books = std::move(right.books);
		size = std::move(right.size);
		right.books = nullptr;
		right.size = 0;

		return *this;
	}

	Book& operator[](std::size_t index)
	{
		return books[index];
	}

	const Book& operator[](std::size_t index) const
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

std::ostream& operator<<(std::ostream& out, const Library& library)
{
	int i;

	if (library.GetSize() > 0)
	{
		out << "####### BIBLIOTEKA #######" << std::endl << std::endl;

		for (i = 0; i < library.GetSize(); i++)
		{
			out << library[i] << std::endl;
		}
		return out << std::endl;
	}

	return out << "[pusta biblioteka]";
}

