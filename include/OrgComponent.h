#pragma once

#include <string>
using namespace std;

class Employee;

// Общий интерфейс сотрудника и подразделения.
class OrgComponent {
public:
    virtual ~OrgComponent() = default;
    virtual string getName() const = 0;
    virtual double getMonthlySalaryBudget() const = 0;
    virtual int getStaffCount() const = 0;
    virtual void displayHierarchy(int indentLevel = 0) const = 0;
    virtual const Employee* findHighestPaid() const = 0;
};
