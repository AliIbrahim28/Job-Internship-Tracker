// InternshipApplication.h
#ifndef INTERNSHIPAPPLICATION_H
#define INTERNSHIPAPPLICATION_H

#include "application.h"

class InternshipApplication : public Application {
private:
    string duration;        // e.g. "3 months", "6 months"

public:
    // Constructors
    InternshipApplication();
    InternshipApplication(Company company, string role, string dateApplied,
                          string deadline, string duration);

    // Getter & Setter
    string getDuration() const;
    void   setDuration(string duration);

    string getType()const override;
    // Override display
    void display() const override;
};

#endif