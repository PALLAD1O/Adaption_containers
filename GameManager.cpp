#include "GameManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;
void wait();
int editMenu(const Game& target) {
	int sw;
	cout << "Редактирование игры: " << target.getTitle() << "\n";
	cout << "\t1. Название\n";
	cout << "\t2. Жанр\n";
	cout << "\t3. Бюджет\n";
	cout << "\t4. Рейтинг\n";
	cout << "\t5. Дата выхода\n";
	cout << "\t6. Разработчик\n";
	cout << "0. Назад\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 6) {
		cout << "Ошибка ввода. Повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
GameManager::GameManager() {}
void GameManager::logAction(const string& action) { actionHistory.push(action); }
void GameManager::addGame(const Game& g) {
	games.push(g);
	logAction("Добавлена игра: " + g.getTitle());
}
bool GameManager::removeGame(const string& title) {
	priority_queue<Game> tempQueue;
	bool found = false;
	while (!games.empty()) {
		Game current = games.top();
		games.pop();
		if (current.getTitle() == title && !found) {
			found = true;
		} else {
			tempQueue.push(current);
		}
	}
	games = tempQueue;
	if (found) logAction("Удалена игра: " + title);
	return found;
}

void GameManager::editGame(const string& title) {
	priority_queue<Game> tempQueue;
	Game target;
	bool found = false;
	while (!games.empty()) {
		Game current = games.top();
		games.pop();
		if (current.getTitle() == title && !found) {
			target = current;
			found = true;
		} else tempQueue.push(current);
	}
	if (!found) {
		games = tempQueue;
		cout << "Игра не найдена\n";
		return;
	}
	do {
		system("cls");
		switch (editMenu(target)) {
		case 1:
		{
			cout << "Введите новое название: ";
			string newTitle;
			getline(cin, newTitle);
			target.setTitle(newTitle);
			logAction("Изменено название игры " + title);
			wait();
			break;
		}
		case 2:
		{
			cout << "Введите новый жанр: ";
			string newGenre;
			getline(cin, newGenre);
			target.setGenre(newGenre);
			logAction("Изменён жанр игры " + title);
			wait();
			break;
		}
		case 3:
		{
			cout << "Введите новый бюджет: ";
			double newBudget;
			cin >> newBudget;
			cin.ignore();
			target.setBudget(newBudget);
			logAction("Изменён бюджет игры " + title);
			wait();
			break;
		}
		case 4:
		{
			cout << "Введите новый рейтинг: ";
			double newRating;
			cin >> newRating;
			cin.ignore();
			target.setRating(newRating);
			logAction("Изменён рейтинг игры " + title);
			wait();
			break;
		}
		case 5:
		{
			int d, m, y;
			cout << "Введите День Месяц Год: ";
			cin >> d >> m >> y;
			cin.ignore();
			target.setReleaseDate(Date(d, m, y));
			logAction("Изменена дата релиза игры " + title);
			wait();
			break;
		}
		case 6:
		{
			string name, spec;
			cout << "Введите имя разработчика: "; getline(cin, name);
			cout << "Специализация: "; getline(cin, spec);
			target.setLeadDev(Developer(name, spec));
			logAction("Изменён разработчик игры " + title);
			wait();
			break;
		}
		case 0:
		{
			tempQueue.push(target);
			games = tempQueue;
			cout << "Выход в главное меню...\n";
			wait();
			return;
		}
		}
	} while (true);
}
Game* GameManager::searchGame(const string& title) {
	priority_queue<Game> tempQueue;
	Game* result = nullptr;
	while (!games.empty()) {
		Game current = games.top();
		games.pop();
		tempQueue.push(current);
		if (current.getTitle() == title) {
			result = new Game(current);
		}
	}
	games = tempQueue;
	return result;
}
void GameManager::addTestData() {
	Game game1("The Witcher 3: Wild Hunt", "RPG", 81000000.0, 9.8, Date(19, 5, 2015), Developer("Конрад Томашкевич", "Разработчик игр"));
	addGame(game1);
	Game game2("Cyberpunk 2077", "Action RPG", 316000000.0, 7.5, Date(10, 12, 2020), Developer("Габриэль Аматанджело", "Ведущий дизайнер"));
	addGame(game2);
	Game game3("Red Dead Redemption 2", "Action-Adventure", 540000000.0, 9.7, Date(26, 10, 2018), Developer("Дэн Хаузер", "Креативный директор"));
	addGame(game3);
	Game game4("Elden Ring", "Action RPG", 200000000.0, 9.5, Date(25, 2, 2022), Developer("Хидэтака Миядзаки", "Директор"));
	addGame(game4);
	Game game5("Baldur's Gate 3", "RPG", 100000000.0, 9.6, Date(3, 8, 2023), Developer("Свен Винке", "СЕО и Директор"));
	addGame(game5);
	logAction("Загружены тестовые данные (последние 5 игр)");
}
void GameManager::displayAll() const {
	priority_queue<Game> tempQueue = games;
	cout << "+-------------------------+-----------------+---------+------+\n";
	cout << "| Название                | Жанр            | Рейтинг | Год  |\n";
	cout << "+-------------------------+-----------------+---------+------+\n";
	while (!tempQueue.empty()) {
		Game g = tempQueue.top();
		tempQueue.pop();
		cout << "| " << left << setw(24) << g.getTitle() << "| " << setw(16) << g.getGenre() << "| " << setw(8) << g.getRating() << "| " << setw(5) << g.getReleaseDate().getYear() << "|\n";
	}
	cout << "+-------------------------+-----------------+---------+------+\n";
}
void GameManager::displayHistory() const {
	stack<string> tempStack = actionHistory;
	cout << "История действиий: \n";
	if (tempStack.empty()) {
		cout << "История пуста.\n";
		return;
	}
	while (!tempStack.empty()) {
		cout << "- " << tempStack.top() << "\n";
		tempStack.pop();
	}
}
void GameManager::saveToFile(const string& filename) {
	ofstream outFile(filename);
	if (!outFile) return;
	priority_queue<Game> tempQueue = games;
	outFile << tempQueue.size() << "\n";
	while (!tempQueue.empty()) {
		Game g = tempQueue.top();
		tempQueue.pop();
		outFile << g.getTitle() << "\n"
			<< g.getGenre() << "\n"
			<< g.getBudget() << "\n"
			<< g.getRating() << "\n"
			<< g.getReleaseDate().getDay() << " "
			<< g.getReleaseDate().getMonth() << " "
			<< g.getReleaseDate().getYear() << "\n"
			<< g.getLeadDev().getName() << "\n"
			<< g.getLeadDev().getSpecialization() << "\n";
	}
	outFile.close();
	logAction("Данные сохранены в файл");
}
void GameManager::loadFromFile(const string& filename) {
	ifstream inFile(filename);
	if (!inFile) return;
	int count;
	inFile >> count;
	string ignore;
	getline(inFile, ignore);
	for (int i = 0; i < count; ++i) {
		string title, genre, devName, devSpec;
		double budget, rating;
		int d, m, y;
		getline(inFile, title);
		getline(inFile, genre);
		inFile >> budget >> rating >> d >> m >> y;
		getline(inFile, ignore);
		getline(inFile, devName);
		getline(inFile, devSpec);
		Game g(title, genre, budget, rating, Date(d, m, y), Developer(devName, devSpec));
		games.push(g);
	}
	inFile.close();
	logAction("Данные загружены из файла");
}
int GameManager::getSize() const { return games.size(); }