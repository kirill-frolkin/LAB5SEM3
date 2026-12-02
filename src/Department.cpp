#include "Department.h"
#include "Employee.h"
#include <iostream>
#include <utility>

Department::Department(const string &name) : name(name) {}
string Department::getName() const { return name; }
void Department::add(unique_ptr<OrgComponent> component)
{
    if (component)
        children.push_back(move(component));
}
// Удаляет первый непосредственный дочерний элемент с таким именем.
bool Department::remove(const string &childName)
{
    for (auto it = children.begin(); it != children.end(); ++it)
    {
        if ((*it)->getName() == childName)
        {
            children.erase(it);
            return true;
        }
    }
    return false;
}
Department *Department::findDepartment(const string &departmentName)
{
    if (name == departmentName)
        return this;
    for (const auto &child : children)
    {
        auto department = dynamic_cast<Department *>(child.get());
        if (department)
        {
            Department *result = department->findDepartment(departmentName);
            if (result)
                return result;
        }
    }
    return nullptr;
}
double Department::getMonthlySalaryBudget() const
{
    double total = 0;
    for (const auto &child : children)
        total += child->getMonthlySalaryBudget();
    return total;
}
int Department::getStaffCount() const
{
    int count = 0;
    for (const auto &child : children)
        count += child->getStaffCount();
    return count;
}
void Department::displayHierarchy(int indentLevel) const
{
    cout << string(indentLevel * 2, ' ') << name << " (подразделение)" << endl;
    for (const auto &child : children)
        child->displayHierarchy(indentLevel + 1);
}
const Employee *Department::findHighestPaid() const
{
    const Employee *best = nullptr;
    for (const auto &child : children)
    {
        const Employee *candidate = child->findHighestPaid();
        if (candidate && (!best || candidate->getMonthlySalaryBudget() >
                                       best->getMonthlySalaryBudget()))
            best = candidate;
    }
    return best;
}
