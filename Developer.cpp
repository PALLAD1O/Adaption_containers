#include "Developer.h"
using namespace std;
Developer::Developer() : Employee(), specialization("Основная") {}
Developer::Developer(const string& n, const string& spec) : Employee(n), specialization(spec) {}

string Developer::getSpecialization() const { return specialization; }
void Developer::setSpecialization(const string& spec) { specialization = spec; }

string Developer::getRole() const { return "Разработчик"; }

string Developer::toString() const { return name + " (" + specialization + ")"; }