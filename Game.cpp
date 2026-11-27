#include "Game.h"
#include <sstream>
using namespace std;
Game::Game() : title("Untitled"), genre("Unknown"), budget(0.0), rating(0.0) {}
Game::Game(const string& t, const string& g, double b, double r, const Date& d, const Developer& dev) : title(t), genre(g), budget(b), rating(r), releaseDate(d), leadDev(dev) {}

string Game::getTitle() const { return title; }
string Game::getGenre() const { return genre; }
double Game::getBudget() const { return budget; }
double Game::getRating() const { return rating; }
Date Game::getReleaseDate() const { return releaseDate; }
Developer Game::getLeadDev() const { return leadDev; }

void Game::setTitle(const string& t) { title = t; }
void Game::setGenre(const string& g) { genre = g; }
void Game::setBudget(double b) { budget = b; }
void Game::setRating(double r) { rating = r; }
void Game::setReleaseDate(const Date& d) { releaseDate = d; }
void Game::setLeadDev(const Developer& dev) { leadDev = dev; }

bool Game::operator<(const Game& other) const { return this->rating < other.rating; }

string Game::toString() const {
	stringstream ss;
	ss << title << " | " << genre << " | " << budget << "$ | " << rating << " | " << releaseDate.toString() << " | " << leadDev.toString();
	return ss.str();
}