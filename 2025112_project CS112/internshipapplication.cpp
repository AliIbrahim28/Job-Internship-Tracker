#include<iostream>
#include"internshipapplication.h"
using namespace std;


//constructor default
InternshipApplication::InternshipApplication() : Application(), duration("0 months") {}

InternshipApplication::InternshipApplication(Company company, string role, string dateApplied,string deadline, string duration): Application(company, role, dateApplied, deadline), duration(duration) {}

string InternshipApplication::getDuration() const {
    return duration;
}

void InternshipApplication::setDuration(string duration) {
    this->duration = duration;
}

string InternshipApplication::getType() const {
    return "Internship";
}


void InternshipApplication::display() const {
    Application::display();  // call base class display to show common info
    cout << "Duration: " << duration << endl;
}
