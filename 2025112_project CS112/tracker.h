// Tracker.h
#ifndef TRACKER_H
#define TRACKER_H

#include <vector>
#include "application.h"
#include "internshipapplication.h"
#include "jobapplication.h"

using namespace std;

class Tracker {
private:
    vector<Application*> applications;   // dynamic — grows as user adds

public:
    // Constructor & Destructor
    
    ~Tracker();                          // deleting all pointers to avoid memory leak

    // Add
    void addApplication(Application* app);

    // Display
    void displayAll()                    const;
    void displayByStatus(string status)  const;

    // Search
    Application* searchByCompany(string name) const;

    // Update
    void updateStatus(int index, string newStatus);

    // Add interview to a specific application
    void addInterviewTo(int index, Interview* interview);

    // Getter — ReportGenerator will need this
    vector<Application*> getApplications() const;

    // Total count
    int getCount() const;
};

#endif