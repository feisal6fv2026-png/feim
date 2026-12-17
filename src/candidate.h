#ifndef CANDIDATE_H
#define CANDIDATE_H

#include <string>

enum class Status {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

inline std::string statusToString(Status s) {
    switch (s) {
        case Status::VALID: return "VALID";
        case Status::DATA_INCOMPLETE: return "DATA_INCOMPLETE";
        case Status::INVALID: return "INVALID";
    }
    return "UNKNOWN";
}

struct Candidate {
    std::string id;
    std::string nama;
    double volumeTersedia = 0.0;
    double indeksKualitas = 0.0;
    double kontinuitas = 0.0;
    double kebutuhan = 0.0;
    double defisit = 0.0;
    double jarak = 0.0;
    Status status = Status::VALID;
    std::string alasanStatus;

    double scoreVolume = 0.0;
    double scoreKualitas = 0.0;
    double scoreKontinuitas = 0.0;
    double scoreKebutuhan = 0.0;
    double scoreDefisit = 0.0;
    double scoreJarak = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

#endif
