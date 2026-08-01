#include<iostream>
#include"tracker.h"
using namespace std;


Tracker::~Tracker() {
    // Delete all dynamically allocated applications to prevent memory leaks
    for (Application* app : applications) {
        delete app;
    }
}

void Tracker::addApplication(Application* app) {
    applications.push_back(app);
}

void Tracker::displayAll() const {
    if (applications.empty()) {
        cout << "No applications to display." << endl;
        return;
    }
    for (const Application* app : applications) {
        app->display();
        cout << "------------------------" << endl; 
    }
}

void Tracker::displayByStatus(string status) const {
    bool found = false;
    for (const Application* app : applications) {
        if (app->getStatus() == status) {
            app->display();
            cout << "------------------------" << endl; 
            found = true;
        }
    }
    if (!found) {
        cout << "No applications with status '" << status << "' found." << endl;
    }
}

Application* Tracker::searchByCompany(string name) const {
    for (Application* app : applications) {
        if (app->getCompany().getName() == name) {
            return app;    // found it 
        }
    }
    return nullptr;        // not found
}

void Tracker::updateStatus(int index, string newStatus) {
    if (index < 0 || index >= applications.size()) {
        cout << "Invalid index. No application updated." << endl;
        return;
    }
    applications[index]->setStatus(newStatus);
    cout << "Application status updated successfully." << endl;
}

void Tracker::addInterviewTo(int index, Interview* interview) {
    if (index < 0 || index >= applications.size()) {
        cout << "Invalid index. No interview added." << endl;
        return;
    }
    applications[index]->addInterview(interview);
    cout << "Interview added successfully to application at index " << index << "." << endl;
}

vector<Application*> Tracker::getApplications() const {
    return applications;
}


int Tracker::getCount() const {
    return applications.size();
}



