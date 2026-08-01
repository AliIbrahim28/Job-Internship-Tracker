#include"technicalinterview.h"
#include<iostream>
using namespace std;


TechnicalInterview::TechnicalInterview() : Interview(), topic(""), difficultyRating(1) {
    // Default constructor initializes with default Interview and empty topic, rating 1
}

TechnicalInterview::TechnicalInterview(string d, string n, string r, string t, int dr)
    : Interview(d, n, r), topic(t), difficultyRating(dr) {
    // Parameterized constructor initializes base Interview and topic
}

string TechnicalInterview::getTopic() const {
    return topic;
}

int TechnicalInterview::getDifficultyRating() const {
    return difficultyRating;
}

void TechnicalInterview::setTopic(string t) {
    topic = t;
}

void TechnicalInterview::setDifficultyRating(int dr) {
    difficultyRating = dr;
}

void TechnicalInterview::display() const {
    Interview::display();  // Call base class display to show date, notes, result
    cout << "Technical Topic: " << topic << endl;
    cout << "Difficulty Rating: " << difficultyRating << "/5" << endl;
}