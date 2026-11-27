#include "Date.h"
#include <sstream>
#include <iomanip>
using namespace std;
Date::Date() : day(1), month(1), year(2000) {}
Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }

void Date::setDay(int d) { day = d; }
void Date::setMonth(int m) { month = m; }
void Date::setYear(int y) { year = y; }

string Date::toString() const {
	stringstream ss;
	ss << setw(2) << setfill('0') << day << "." << setw(2) << setfill('0') << month << "." << year;
	return ss.str();
}