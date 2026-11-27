#pragma once
#include <string>
class Employee {
protected:
	std::string name;
public:
	Employee();
	Employee(const std::string& n);

	std::string getName() const;
	void setName(const std::string& n);

	virtual std::string getRole() const;
	virtual std::string toString() const;
};
