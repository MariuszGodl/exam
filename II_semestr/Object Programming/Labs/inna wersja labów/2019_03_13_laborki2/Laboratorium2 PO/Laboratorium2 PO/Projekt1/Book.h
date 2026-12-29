#ifndef BOOK_H
#define BOOK_H

#include <ostream>
#include <string>


class Book
{
private:
	std::string author;
	std::string title;
public:
	Book()
	{
	}

	Book(const std::string& author, const std::string& title)
	{
		(*this).author = author;
		(*this).title = title;
	}

	Book(std::string&& author, std::string&& title)
	{
		(*this).author = std::move(author);
		(*this).title = std::move(title);
	}

	Book(const Book& other)
	{
		author = other.author;
		title = other.title;
	}

	Book(Book&& other)
	{
		author = std::move(other.author);
		title = std::move(other.title);
	}

	Book& operator=(const Book& other)
	{
		author = other.author;
		title = other.title;

		return *this;
	}

	Book& operator=(Book&& other)
	{
		author = std::move(other.author);
		title = std::move(other.title);

		return *this;
	}

	const std::string& GetAuthor() const
	{
		return author;
	}

	const std::string& GetTitle() const
	{
		return title;
	}

	void SetAuthor(const std::string& author)
	{
		(*this).author = author;
	}

	void SetTitle(const std::string& title)
	{
		(*this).title = title;
	}

	void SetAuthor(std::string&& author)
	{
		(*this).author = std::move(author);
	}

	void SetTitle(std::string&& title)
	{
		(*this).title = std::move(title);
	}
};

std::ostream& operator<<(std::ostream& out, const Book& book)
{
	if (!book.GetAuthor().empty() && !book.GetTitle().empty())
	{
		return out << book.GetAuthor() << " - " << book.GetTitle();
	}

	return out << "[pusta ksiazka]";
}



