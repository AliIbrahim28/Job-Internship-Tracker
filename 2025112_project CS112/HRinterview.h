// HRInterview.h
#ifndef HRINTERVIEW_H
#define HRINTERVIEW_H

#include "interview.h"

class HRInterview : public Interview {
private:
    string interviewerName;

public:
    HRInterview();
    HRInterview(string date, string notes, string result,
                string interviewerName);

    string getInterviewerName() const;
    void   setInterviewerName(string name);

    void display() const override;
};

#endif