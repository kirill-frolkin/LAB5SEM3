#pragma once
#include "OrgComponent.h"
#include <memory>
#include <vector>

class Department : public OrgComponent {
private:
    string name;
    vector<unique_ptr<OrgComponent>> children;
public:
    explicit Department(const string& name);
    string getName() const override;
    void add(unique_ptr<OrgComponent> component);
    bool remove(const string& childName);
    Department* findDepartment(const string& departmentName);
    double getMonthlySalaryBudget() const override;
    int getStaffCount() const override;
    void displayHierarchy(int indentLevel = 0) const override;
    const Employee* findHighestPaid() const override;
};
