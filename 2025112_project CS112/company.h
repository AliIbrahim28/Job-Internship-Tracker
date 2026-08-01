// Company.h
#ifndef COMPANY_H
#define COMPANY_H

#include <string>
using namespace std;

class Company {
private:
    string name;
    string location;
    string industry;

public:
    // Constructors
    Company();
    Company(string name, string location, string industry);

    // Getters
    string getName()     const;
    string getLocation() const;
    string getIndustry() const;

    // Setters
    void setName(string name);
    void setLocation(string location);
    void setIndustry(string industry);

    // Display
    void display() const;
};

#endif