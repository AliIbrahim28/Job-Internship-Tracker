#include"jobapplication.h"
#include<iostream>
using namespace std;
//constructor default
JobApplication::JobApplication() : Application(), salaryExpected(0.0) {}

JobApplication::JobApplication(Company company, string role, string dateApplied,string deadline, double salaryExpected)
    : Application(company, role, dateApplied, deadline), salaryExpected(salaryExpected) {}

double JobApplication::getSalaryExpected() const {
    return salaryExpected;  }

void JobApplication::setSalaryExpected(double salary) {
    salaryExpected = salary; }

void JobApplication::display() const {
    Application::display();  // call base class display to show common info
    cout << "Expected Salary: $" << salaryExpected << endl;
}


string JobApplication::getType() const {
    return "Job";   
}

