#include "UserInterface.h"
#include <iostream>
#include <limits>
#include <string>
using namespace std;
UserInterface::UserInterface() {
    manager.addTestData();
}
void UserInterface::clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
GameManager& UserInterface::getManager() { return manager; }
void UserInterface::inputGame(Game& g) {
    string title, genre, devName, devSpec;
    double budget, rating;
    int d, m, y;
    cout << "Название игры: "; getline(cin, title);
    cout << "Жанр: "; getline(cin, genre);
    cout << "Бюджет ($): "; cin >> budget;
    cout << "Рейтинг (0-10): "; cin >> rating;
    cout << "Дата выхода (День Месяц Год): "; cin >> d >> m >> y;
    cout << "Имя ведущего разработчика: "; clearBuffer(); getline(cin, devName);
    cout << "Специализация разработчика: "; getline(cin, devSpec);
    g = Game(title, genre, budget, rating, Date(d, m, y), Developer(devName, devSpec));
}