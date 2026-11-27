#pragma once
#include "GameManager.h"
class UserInterface {
	GameManager manager;

	void clearBuffer();
public:
	GameManager& getManager();
	void inputGame(Game& g);
	UserInterface();
};