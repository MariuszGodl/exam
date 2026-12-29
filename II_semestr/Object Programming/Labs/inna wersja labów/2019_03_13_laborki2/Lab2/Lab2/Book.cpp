#pragma once
#include <ostream>
#include <string>
#include "Book.h"
#include "Library.h"



Book::Book()
	{
	}

Book::Book(const std::string& author, const std::string& title)
	{
		(*this).author = author;
		(*this).title = title;
	}

Book::Book(std::string&& author, std::string&& title)
	{
		(*this).author = std::move(author);
		(*this).title = std::move(title);
	}

Book::Book(const Book& other)
	{
		author = other.author;
		title = other.title;
	}

Book::Book(Book&& other)
	{
		author = std::move(other.author);
		title = std::move(other.title);
	}

Book& Book::operator=(const Book& other)
	{
		author = other.author;
		title = other.title;

		return *this;
	}

Book& Book::operator=(Book&& other)
	{
		author = std::move(other.author);
		title = std::move(other.title);

		return *this;
	}

const std::string& Book::GetAuthor() const
	{
		return author;
	}

const std::string& Book::GetTitle() const
	{
		return title;
	}

void Book::SetAuthor(const std::string& author)
	{
		(*this).author = author;
	}

void Book::SetTitle(const std::string& title)
	{
		(*this).title = title;
	}

void Book::SetAuthor(std::string&& author)
	{
		(*this).author = std::move(author);
	}

void Book::SetTitle(std::string&& title)
	{
		(*this).title = std::move(title);
	}

std::ostream& operator<<(std::ostream& out, const Book& book)
{
	if (!book.GetAuthor().empty() && !book.GetTitle().empty())
	{
		return out << book.GetAuthor() << " - " << book.GetTitle();
	}
	return out << "Pusta ksiazka!";
}