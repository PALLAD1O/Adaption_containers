#pragma once
#include "Date.h"
#include "Developer.h"
#include <string>
class Game {
	std::string title;
	std::string genre;
	double budget;
	double rating;
	Date releaseDate;
	Developer leadDev;
public:
	Game();
	Game(const std::string& t, const std::string& g, double b, double r, const Date& d, const Developer& dev);

	std::string getTitle() const;
	std::string getGenre() const;
	double getBudget() const;
	double getRating() const;
	Date getReleaseDate() const;
	Developer getLeadDev() const;

	void setTitle(const std::string& t);
	void setGenre(const std::string& g);
	void setBudget(double b);
	void setRating(double r);
	void setReleaseDate(const Date& d);
	void setLeadDev(const Developer& dev);

	bool operator<(const Game& other) const;

	std::string toString() const;
};