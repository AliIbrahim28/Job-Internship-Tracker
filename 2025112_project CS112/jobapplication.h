// JobApplication.h
#ifndef JOBAPPLICATION_H
#define JOBAPPLICATION_H

#include "application.h"

class JobApplication : public Application {
private:
    double salaryExpected;      // expected salary

public:
    // Constructors
    JobApplication();
    JobApplication(Company company, string role, string dateApplied,
                   string deadline, double salaryExpected);

    // Getter & Setter
    double getSalaryExpected() const;
    void   setSalaryExpected(double salary);

    // Override display
    void display() const override;

    string getType() const override;
};

#endif