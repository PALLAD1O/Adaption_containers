#include "Employee.h"
using namespace std;
Employee::Employee() : name("Неизвестно") {}
Employee::Employee(const string& n) : name(n) {}

string Employee::getName() const { return name; }
void Employee::setName(const string& n) { name = n; }

string Employee::getRole() const { return "Сотрудник"; }

string Employee::toString() const { return name + " (" + getRole() + ")"; }