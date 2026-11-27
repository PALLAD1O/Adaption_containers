#pragma once
#include "Employee.h"
class Developer : public Employee {
	std::string specialization;
public:
	Developer();
	Developer(const std::string& n, const std::string& spec);

	std::string getSpecialization() const;
	void setSpecialization(const std::string& spec);

	std::string getRole() const override;
	std::string toString() const override;
};