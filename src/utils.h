#ifndef UTILS_H
#define UTILS_H

#include "candidate.h"
#include "linked_list.h"
#include <string>

std::string trim(const std::string& s);
bool parseDoubleStrict(const std::string& s, double& out);
Candidate validateCandidate(Candidate c);
struct LoadResult {
    Node* head = nullptr;
    int totalRows = 0;
    int loaded = 0;
    int skipped = 0;
    std::string error;
};
LoadResult loadCsvToList(const std::string& path);
void printCandidateDetail(const Candidate& c);

#endif
