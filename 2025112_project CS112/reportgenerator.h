// ReportGenerator.h
#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include "tracker.h"

using namespace std;

class ReportGenerator {
private:
    Tracker& tracker;        // reference to tracker  aggregation

public:
    // Constructor
    ReportGenerator(Tracker& tracker);

    // Reports
    void printSummary()        const;   // total apps, interviews, offers
    void printByStatus()       const;   // count of each status
    void printAllDetails()     const;   // full display of every application
};

#endif