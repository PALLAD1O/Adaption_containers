#include "UserInterface.h"
#include <windows.h>
#include <limits>
#include <iostream>
#include <conio.h>
using namespace std;
void wait() {
	cout << "Нажмите любую клавишу для продолжения...\n";
	char ch = _getch();
}
int menu() {
	int sw;
	cout << "Меню:\n";
	cout << "\t1. Добавить игру\n";
	cout << "\t2. Удалить игру\n";
	cout << "\t3. Редактировать игру\n";
	cout << "\t4. Поиск игры\n";
	cout << "\t5. Показать все игры\n";
	cout << "\t6. Показать историю действий\n";
	cout << "\t7. Загрузить тестовые данные\n";
	cout << "\t0. Выход\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 7) {
		cout << "Ошибка ввода. Повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	UserInterface ui;
	ui.getManager().loadFromFile("games_data.txt");
	do {
		system("cls");
		switch (menu()) {
		case 1:
		{
			Game newGame;
			ui.inputGame(newGame);
			ui.getManager().addGame(newGame);
			cout << "Игра успешно добавлена!\n";
			wait();
			break;
		}
		case 2:
		{
			string title;
			cout << "Введите название игры для удаления: ";
			getline(cin, title);
			if (ui.getManager().removeGame(title)) cout << "Игра удалена.\n"; else cout << "Игра не найдена.\n";
			wait();
			break;
		}
		case 3:
		{
			string title;
			cout << "Введите название игры для редактирования: ";
			getline(cin, title);
			ui.getManager().editGame(title);
			break;
		}
		case 4:
		{
			string title;
			cout << "Введите название игры для поиска: ";
			getline(cin, title);
			Game* found = ui.getManager().searchGame(title);
			if (found) {
				cout << "\nНайдено:\n" << found->toString() << "\n";
				delete found;
			} else {
				cout << "Игра не найдена.\n";
			}
			wait();
			break;
		}
		case 5:
		{
			if (ui.getManager().getSize() == 0) cout << "Список игр пуст.\n"; else ui.getManager().displayAll();
			wait();
			break;
		}
		case 6:
		{
			ui.getManager().displayHistory();
			wait();
			break;
		}
		case 7:
		{
			ui.getManager().addTestData();
			wait();
			break;
		}
		case 0:
		{
			ui.getManager().saveToFile("games_data.txt");
			cout << "Программа завершена...\n";
			return 0;
		}
		}
	} while (true);
}