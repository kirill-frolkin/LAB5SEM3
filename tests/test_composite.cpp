#include "Department.h"
#include "Employee.h"
#include <cassert>
#include <iostream>
#include <memory>

int main() {
    Department company("Компания");
    assert(company.getStaffCount() == 0);
    assert(company.getMonthlySalaryBudget() == 0);
    assert(company.findHighestPaid() == nullptr);
    assert(!company.remove("Нет"));
    assert(company.findDepartment("Компания") == &company);
    assert(company.findDepartment("Нет") == nullptr);
    auto branch = make_unique<Department>("Отдел");
    branch->add(make_unique<Employee>("Анна", "Разработчик", 100, 20));
    branch->add(make_unique<Employee>("Иван", "Тестировщик", 150, 10));
    company.add(move(branch));
    company.add(make_unique<Employee>("Олег", "Маркетолог", 80, 10));
    assert(company.findDepartment("Отдел") != nullptr);
    assert(company.getStaffCount() == 3);
    assert(company.getMonthlySalaryBudget() == 370);
    assert(company.findHighestPaid()->getName() == "Иван");
    assert(company.remove("Отдел"));
    assert(company.findDepartment("Отдел") == nullptr);
    assert(company.getStaffCount() == 1);
    assert(company.getMonthlySalaryBudget() == 90);
    assert(company.findHighestPaid()->getName() == "Олег");
    cout << "Все проверки пройдены." << endl;
}
