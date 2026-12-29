#pragma once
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

	Book(const std::string& author, const std::string& title) //l-referencja (zwyk³a referencja)
	{
		(*this).author = author;
		(*this).title = title;
	}

	Book(std::string&& author, std::string&& title) //r-referencja
	{
		(*this).author = std::move(author); //dziêki std::move jest to r refencja zamiast zwyk³ej referencji
		(*this).title = std::move(title);
	}

	Book(const Book& other) //konstruktor kopiujacy
	{
		author = other.author;
		title = other.title;
	}

	Book(Book&& other) //konstruktor przenoszacy
	{
		author = std::move(other.author);
		title = std::move(other.title);
	}

	Book& operator=(const Book& other) //kopiuj¹cy operator przypisania	
	{
		author = other.author;
		title = other.title;

		return *this;
	}

	Book& operator=(Book&& other) //przenosz¹cy operator przypisania klasy Book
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

	void SetAuthor(const std::string& author) //setery ze stalymi l-referancjami
	{
		(*this).author = author;
	}

	void SetTitle(const std::string& title)
	{
		(*this).title = title;
	}

	void SetAuthor(std::string&& author) //setery  z r-referencjami
	{
		(*this).author = std::move(author);
	}

	void SetTitle(std::string&& title)
	{
		(*this).title = std::move(title);
	}
};

std::ostream& operator<<(std::ostream& out, const Book& book) //operator wypisania na strumien std::ostream
{
	if (!book.GetAuthor().empty() && !book.GetTitle().empty())
	{
		return out << book.GetAuthor() << " - " << book.GetTitle();
	}

	return out << "Pusta ksiazka!";
}
