#pragma once
#include "Game.h"
#include <queue>
#include <stack>
#include <vector>
#include <string>
class GameManager {
	std::priority_queue<Game> games;
	std::stack<std::string> actionHistory;

	void logAction(const std::string& action);
public:
	GameManager();

	void addGame(const Game& g);
	bool removeGame(const std::string& title);
	void editGame(const std::string& title);
	Game* searchGame(const std::string& title);
	void addTestData();

	void displayAll() const;
	void displayHistory() const;

	void saveToFile(const std::string& filename);
	void loadFromFile(const std::string& filename);

	int getSize() const;
};