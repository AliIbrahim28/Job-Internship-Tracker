// TechnicalInterview.h
#ifndef TECHNICALINTERVIEW_H
#define TECHNICALINTERVIEW_H

#include "interview.h"

class TechnicalInterview : public Interview {
private:
    string topic;           // e.g. DSA,OOP ETC
    int difficultyRating;   // 1 to 5

public:
    TechnicalInterview();
    TechnicalInterview(string date, string notes, string result,
                       string topic, int difficultyRating);

    string getTopic()           const;
    int    getDifficultyRating() const;

    void setTopic(string topic);
    void setDifficultyRating(int rating);

    void display() const override;
};

#endif