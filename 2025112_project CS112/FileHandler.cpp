#include "FileHandler.h"
#include "internshipapplication.h"
#include "jobapplication.h"
#include "technicalinterview.h"
#include "HRinterview.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

FileHandler::FileHandler(string filename) {
    this->filename = filename;
}

void FileHandler::saveToFile(const Tracker& tracker) const {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file for saving." << endl;
        return;
    }

    for (Application* app : tracker.getApplications()) {
        // Determine type
        InternshipApplication* intern = dynamic_cast<InternshipApplication*>(app);
        JobApplication*        job    = dynamic_cast<JobApplication*>(app);

        string type      = intern ? "INTERNSHIP" : "JOB";
        string extraField = intern ? intern->getDuration()
                                   : to_string(job->getSalaryExpected());

        file << type << "|"
             << app->getCompany().getName()     << "|"
             << app->getCompany().getLocation() << "|"
             << app->getCompany().getIndustry() << "|"
             << app->getRole()                  << "|"
             << app->getDateApplied()           << "|"
             << app->getDeadline()              << "|"
             << app->getStatus()                << "|"
             << extraField                      << "\n";

        // Save interviews
        for (Interview* iv : app->getInterviews()) {
            TechnicalInterview* tech = dynamic_cast<TechnicalInterview*>(iv);
            HRInterview*        hr   = dynamic_cast<HRInterview*>(iv);

            if (tech) {
                file << "INTERVIEW|TECHNICAL|"
                     << tech->getDate()             << "|"
                     << tech->getNotes()            << "|"
                     << tech->getResult()           << "|"
                     << tech->getTopic()            << "|"
                     << tech->getDifficultyRating() << "\n";
            } else if (hr) {
                file << "INTERVIEW|HR|"
                     << hr->getDate()              << "|"
                     << hr->getNotes()             << "|"
                     << hr->getResult()            << "|"
                     << hr->getInterviewerName()   << "\n";
            }
        }

        file << "END\n";  // marks end of one application block
    }

    file.close();
    cout << "Data saved to " << filename << endl;
}

void FileHandler::loadFromFile(Tracker& tracker) const {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "No existing save file found. Starting fresh." << endl;
        return;
    }

    string line;
    Application* currentApp = nullptr;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;

        while (getline(ss, token, '|')) {
            fields.push_back(token);
        }

        if (fields[0] == "INTERNSHIP") {
            Company c(fields[1], fields[2], fields[3]);
            currentApp = new InternshipApplication(c, fields[4], fields[5], fields[6], fields[8]);
            currentApp->setStatus(fields[7]);

        } else if (fields[0] == "JOB") {
            Company c(fields[1], fields[2], fields[3]);
            currentApp = new JobApplication(c, fields[4], fields[5], fields[6], stod(fields[8]));
            currentApp->setStatus(fields[7]);

        } else if (fields[0] == "INTERVIEW" && currentApp != nullptr) {
            if (fields[1] == "TECHNICAL") {
                TechnicalInterview* tech = new TechnicalInterview(
                    fields[2], fields[3], fields[4], fields[5], stoi(fields[6])
                );
                currentApp->addInterview(tech);
            } else if (fields[1] == "HR") {
                HRInterview* hr = new HRInterview(
                    fields[2], fields[3], fields[4], fields[5]
                );
                currentApp->addInterview(hr);
            }

        } else if (fields[0] == "END" && currentApp != nullptr) {
            tracker.addApplication(currentApp);
            currentApp = nullptr;
        }
    }

    file.close();
    cout << "Data loaded from " << filename << endl;
}
