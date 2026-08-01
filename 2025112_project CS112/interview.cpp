#include"interview.h"
#include<iostream>
using namespace std;


Interview::Interview() : date(""), notes(""), result("Pending") {
    // Default constructor
}

Interview::Interview(string d, string n, string r) {
    date = d;
    notes = n;
    result = r;
    // Parameterized constructor initializes with given values
}

string Interview::getDate() const {
    return date;
}

string Interview::getNotes() const {
    return notes;
}   

string Interview::getResult() const {
    return result;
}

void Interview::setDate(string d) {
    date = d;
}

void Interview::setNotes(string n) {
    notes = n;
}

void Interview::setResult(string r) {
    result = r;
}

void Interview::display() const {
    cout << "Interview Date: " << date << endl;
    cout << "Notes: " << notes << endl;
    cout << "Result: " << result << endl;
}

Interview::~Interview() {
    
}
