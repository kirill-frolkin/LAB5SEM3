#pragma once
#include "OrgComponent.h"

class Employee : public OrgComponent {
private:
    string name;
    string position;
    double salary;
    double bonus;
public:
    Employee(const string& name, const string& position, double salary, double bonus);
    string getName() const override;
    double getMonthlySalaryBudget() const override;
    int getStaffCount() const override;
    void displayHierarchy(int indentLevel = 0) const override;
    const Employee* findHighestPaid() const override;
};
