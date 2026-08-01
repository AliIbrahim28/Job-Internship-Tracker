#include"HRinterview.h"
#include<iostream>
using namespace std;


HRInterview::HRInterview() : Interview() {
    interviewerName = "";
}

HRInterview::HRInterview(string date, string notes, string result, string interviewerName)
    : Interview(date, notes, result) {
    this->interviewerName = interviewerName;
}

string HRInterview::getInterviewerName() const {
    return interviewerName;
}

void HRInterview::setInterviewerName(string name) {
    interviewerName = name;
}

void HRInterview::display() const {
    Interview::display();  // call base class display to show common info
    cout << "Interviewer: " << interviewerName << endl;
}


