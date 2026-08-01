// Application.h
#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include <vector>
#include "company.h"      //we include Company because Application HAS a Company
#include "interview.h" 

using namespace std;

class Application {
protected:                 // protected so child classes can access these
    Company company;
    string role;
    string dateApplied;
    string deadline;
    string status;
    vector<Interview*> interviews; 

public:
    // Constructors
    Application();
    Application(Company company, string role, string dateApplied, string deadline);

    // Getters
    string getRole()        const;
    string getDateApplied() const;
    string getDeadline()    const;
    string getStatus()      const;
    Company getCompany()    const;

    // Setters
    void setStatus(string status);
    void setRole(string role);

    void addInterview(Interview* interview);
    void displayInterviews() const;

    // Virtual display 
    virtual void display() const;
    vector<Interview*> getInterviews()        const;
    // Virtual destructor 
    virtual ~Application();
    // pure virtual  no implementation in base class
    virtual string getType() const = 0;
};

#endif