// FileHandler.h
#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include "tracker.h"

using namespace std;

class FileHandler {
private:
    string filename;

public:
    FileHandler(string filename);

    void saveToFile(const Tracker& tracker) const;
    void loadFromFile(Tracker& tracker)     const;
};

#endif
