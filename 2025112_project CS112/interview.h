// Interview.h
#ifndef INTERVIEW_H
#define INTERVIEW_H

#include <string>
using namespace std;

class Interview {
protected:
    string date;
    string notes;
    string result;      // Pending OR Passed OR Failed

public:
    // Constructors
    Interview();
    Interview(string date, string notes, string result);

    // Getters
    string getDate()   const;
    string getNotes()  const;
    string getResult() const;

    // Setters
    void setDate(string date);
    void setNotes(string notes);
    void setResult(string result);

    // Virtual display 
    virtual void display() const;

    // Virtual destructor 
    virtual ~Interview();
};

#endif