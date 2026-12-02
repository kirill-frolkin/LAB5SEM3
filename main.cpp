#include "Department.h"
#include "Employee.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
using namespace std;

enum class MenuChoice
{
    EXIT = 0,
    SHOW_HIERARCHY = 1,
    SHOW_TOTALS = 2,
    SHOW_BACKEND = 3,
    SHOW_HIGHEST_PAID = 4,
    ADD_EMPLOYEE = 5,
    ADD_DEPARTMENT = 6,
    REMOVE_COMPONENT = 7
};

unique_ptr<Department> createExampleCompany()
{
    auto company = make_unique<Department>("IT-компания");
    auto development = make_unique<Department>("Отдел разработки");
    auto frontend = make_unique<Department>("Frontend");
    auto backend = make_unique<Department>("Backend");
    auto marketing = make_unique<Department>("Отдел маркетинга");
    frontend->add(make_unique<Employee>("Анна Смирнова", "Frontend-разработчик", 90000, 10000));
    backend->add(make_unique<Employee>("Иван Орлов", "Backend-разработчик", 120000, 20000));
    backend->add(make_unique<Employee>("Мария Белова", "Тестировщик", 80000, 5000));
    marketing->add(make_unique<Employee>("Олег Кузнецов", "Маркетолог", 70000, 10000));
    development->add(move(frontend));
    development->add(move(backend));
    company->add(move(development));
    company->add(move(marketing));
    return company;
}
void showTotals(const OrgComponent &component)
{
    cout << component.getName() << ": сотрудников — " << component.getStaffCount()
         << ", месячный фонд — " << component.getMonthlySalaryBudget() << " руб." << endl;
}
void showHighestPaid(const OrgComponent &component)
{
    const Employee *best = component.findHighestPaid();
    if (best)
    {
        cout << "Самый высокооплачиваемый сотрудник:" << endl;
        best->displayHierarchy();
    }
    else
        cout << "Сотрудников нет." << endl;
}
void showDemo(Department &company)
{
    cout << "СТРУКТУРА КОМПАНИИ" << endl;
    company.displayHierarchy();
    cout << endl;
    showTotals(company);
    Department *backend = company.findDepartment("Backend");
    if (backend)
        showTotals(*backend);
    showHighestPaid(company);
}
bool readText(const string &prompt, string &value)
{
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
            return false;
        if (value.find_first_not_of(" \t\r") != string::npos)
            return true;
        cout << "Поле не должно быть пустым." << endl;
    }
}
bool readAmount(const string &prompt, double &value)
{
    string line;
    while (readText(prompt, line))
    {
        istringstream input(line);
        if ((input >> value) && (input >> ws).eof() && isfinite(value) && value >= 0)
            return true;
        cout << "Введите неотрицательное число, используя точку для дробной части." << endl;
    }
    return false;
}
Department *requestDepartment(Department &company, const string &prompt)
{
    string name;
    if (!readText(prompt, name))
        return nullptr;
    Department *department = company.findDepartment(name);
    if (!department)
        cout << "Подразделение не найдено. Выберите пункт 1 в меню, чтобы посмотреть названия." << endl;
    return department;
}
void showMenu()
{
    cout << endl;
    cout << "1 — Показать иерархию" << endl;
    cout << "2 — Фонд и численность компании" << endl;
    cout << "3 — Фонд и численность Backend" << endl;
    cout << "4 — Самый высокооплачиваемый сотрудник" << endl;
    cout << "5 — Добавить сотрудника" << endl;
    cout << "6 — Добавить подразделение" << endl;
    cout << "7 — Удалить сотрудника или подразделение" << endl;
    cout << "0 — Выход" << endl;
    cout << "Выбор: ";
}
int main(int argc, char *argv[])
{
    cout << fixed << setprecision(2);
    auto company = createExampleCompany();
    if (argc == 2 && string(argv[1]) == "--demo")
    {
        showDemo(*company);
        return 0;
    }
    if (argc != 1)
    {
        cerr << "Использование: lab5 [--demo]" << endl;
        return 1;
    }
    cout << "Система управления сотрудниками. Загружен пример компании." << endl;
    string line;
    while (true)
    {
        showMenu();
        if (!getline(cin, line))
            break;
        int number;
        istringstream input(line);
        if (!(input >> number) || !(input >> ws).eof())
        {
            cout << "Введите номер пункта меню." << endl;
            continue;
        }
        switch (static_cast<MenuChoice>(number))
        {
        case MenuChoice::SHOW_HIERARCHY:
            company->displayHierarchy();
            break;
        case MenuChoice::SHOW_TOTALS:
            showTotals(*company);
            break;
        case MenuChoice::SHOW_BACKEND:
        {
            Department *backend = company->findDepartment("Backend");
            if (backend)
                showTotals(*backend);
            else
                cout << "Подразделение Backend не найдено." << endl;
            break;
        }
        case MenuChoice::SHOW_HIGHEST_PAID:
            showHighestPaid(*company);
            break;
        case MenuChoice::ADD_EMPLOYEE:
        {
            Department *department = requestDepartment(*company, "Название существующего подразделения для сотрудника: ");
            if (!department)
                break;
            string name, position;
            double salary, bonus;
            if (!readText("ФИО: ", name) || !readText("Должность: ", position) ||
                !readAmount("Оклад: ", salary) || !readAmount("Премия: ", bonus))
                return 0;
            department->add(make_unique<Employee>(name, position, salary, bonus));
            cout << "Сотрудник добавлен." << endl;
            break;
        }
        case MenuChoice::ADD_DEPARTMENT:
        {
            cout << "Сначала укажите существующее подразделение, внутри которого будет новое." << endl;
            cout << "Например: IT-компания, Отдел разработки, Frontend, Backend или Отдел маркетинга." << endl;
            Department *parent = requestDepartment(*company, "Куда добавить подразделение: ");
            if (!parent)
                break;
            string name;
            if (!readText("Название нового подразделения: ", name))
                return 0;
            if (company->findDepartment(name))
                cout << "Подразделение с таким названием уже существует." << endl;
            else
            {
                parent->add(make_unique<Department>(name));
                cout << "Подразделение добавлено." << endl;
            }
            break;
        }
        case MenuChoice::REMOVE_COMPONENT:
        {
            Department *parent = requestDepartment(*company, "Название подразделения, внутри которого нужно удалить элемент: ");
            if (!parent)
                break;
            string name;
            if (!readText("Имя непосредственного сотрудника или отдела: ", name))
                return 0;
            if (parent->remove(name))
                cout << "Элемент удалён." << endl;
            else
                cout << "Элемент не найден в этом подразделении." << endl;
            break;
        }
        case MenuChoice::EXIT:
            return 0;
        default:
            cout << "Такого пункта меню нет." << endl;
        }
    }
}
