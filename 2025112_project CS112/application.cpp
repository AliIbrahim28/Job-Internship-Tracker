#include "application.h"
#include <iostream>
using namespace std;


Application::Application() : company(), role(""), dateApplied(""), deadline(""), status("Applied") {
    // Default constructor initializes with default Company and empty strings
}

Application::Application(Company c, string r, string dA, string dL){
    company = c;
    role = r;
    dateApplied = dA;
    deadline = dL;
    status = "Applied";
// Parameterized constructor initializes with given values and default status
}


string Application::getRole() const {
    return role;
}

string Application::getDateApplied() const {
    return dateApplied;
}

string Application::getDeadline() const {
    return deadline;
}

string Application::getStatus() const {
    return status;
}


Company Application::getCompany() const {
    return company;
}

void Application::setStatus(string s) {
    status = s;
}

void Application::setRole(string r) {
    role = r;
}
void Application::addInterview(Interview* interview) {
    interviews.push_back(interview);
}

void Application::displayInterviews() const {
    for (Interview* i : interviews) {
        i->display();
    }
}

vector<Interview*> Application::getInterviews() const {
    return interviews;
}

void Application::display() const {
    cout << "Role: " << role << endl;
    cout << "Date Applied: " << dateApplied << endl;
    cout << "Deadline: " << deadline << endl;
    cout << "Status: " << status << endl;
    company.display();  // Display company details as well


    //display interview details
    if (interviews.empty()) {
        cout << "Interviews   : None" << endl;
    } else {
        cout << "Interviews   :" << endl;
        displayInterviews();   // 
    }
}

Application::~Application() {
    for(Interview* iv : interviews ){
        delete iv;
    }
    interviews.clear(); 
}




