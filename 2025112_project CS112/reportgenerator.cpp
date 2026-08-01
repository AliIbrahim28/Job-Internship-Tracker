#include "reportgenerator.h"
#include "internshipapplication.h"
#include "jobapplication.h"
#include <iostream>

using namespace std;

// Constructor
ReportGenerator::ReportGenerator(Tracker& tracker) : tracker(tracker) {}

// Summary
void ReportGenerator::printSummary() const {
    int total     = tracker.getCount();
    int internships = 0;
    int jobs        = 0;

    for (Application* app : tracker.getApplications()) {
        if(app->getType() == "Internship") internships++;
        else if(app->getType() == "Job") jobs++;
    }

   
    cout << "SUMMARY REPORT\n";
    cout << "Total Applications : " << total       << endl;
    cout << "Internships        : " << internships  << endl;
    cout << "Jobs               : " << jobs         << endl;
}

// By Status
void ReportGenerator::printByStatus() const {
    int applied   = 0;
    int interview = 0;
    int offered   = 0;
    int rejected  = 0;
    int ghosted   = 0;

    for (Application* app : tracker.getApplications()) {
        string s = app->getStatus();
        if      (s == "Applied")   applied++;
        else if (s == "Interview") interview++;
        else if (s == "Offered")   offered++;
        else if (s == "Rejected")  rejected++;
        else if (s == "Ghosted")   ghosted++;
    }

    int total = tracker.getCount();

    cout << "---------------------------------------\n";
    cout << "Applied            : " << applied   << endl;
    cout << "Interview Scheduled: " << interview << endl;
    cout << "Offered            : " << offered   << endl;
    cout << "Rejected           : " << rejected  << endl;
    cout << "Ghosted            : " << ghosted   << endl;
    cout << "---------------------------------------\n";

    if (total > 0) {
        double successRate = (offered * 100.0) / total;
        cout << "Success Rate       : " << successRate << "%" << endl;
    }

    cout << "=======================================\n";
}

// All Details
void ReportGenerator::printAllDetails() const {
    if (tracker.getCount() == 0) {
        cout << "\nNo applications found.\n";
        return;
    }

    cout << "\n--- Full Application Details ---\n";
    int i = 1;
    for (Application* app : tracker.getApplications()) {
        cout << endl << i++ << " ";
        app->display();
        cout << "---------------------------------------\n";
    }
}