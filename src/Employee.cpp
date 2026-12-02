#include "Employee.h"
#include <iostream>

Employee::Employee(const string& name, const string& position, double salary, double bonus)
    : name(name), position(position), salary(salary), bonus(bonus) {}
string Employee::getName() const { return name; }
double Employee::getMonthlySalaryBudget() const { return salary + bonus; }
int Employee::getStaffCount() const { return 1; }
void Employee::displayHierarchy(int indentLevel) const {
    cout << string(indentLevel * 2, ' ') << name << " — " << position
         << ", выплата: " << getMonthlySalaryBudget() << " руб." << endl;
}
const Employee* Employee::findHighestPaid() const { return this; }
