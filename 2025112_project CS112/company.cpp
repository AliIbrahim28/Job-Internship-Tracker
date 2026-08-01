#include "company.h"
#include <iostream>
using namespace std;

Company::Company() {
    name = "";
    location = "";
    industry = "";
}

Company::Company(string n, string l, string i) {
    name = n;
    location = l;
    industry = i;
}

string Company::getName() const {
    return name;
}

string Company::getLocation() const {
    return location;
}

string Company::getIndustry() const {
    return industry;
}

void Company::setName(string n) {
    name = n;
}

void Company::setLocation(string l) {
    location = l;
}

void Company::setIndustry(string i) {
    industry = i;
}

void Company::display() const {
    cout << "Company Name: " << name << endl;
    cout << "Location: " << location << endl;
    cout << "Industry: " << industry << endl;
}