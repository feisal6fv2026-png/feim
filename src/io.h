#ifndef IO_H
#define IO_H

#include "linked_list.h"
#include <string>

bool readLineSafe(const std::string& prompt, std::string& out);
bool parseMenuInt(const std::string& line, int& out);
bool parseMenuDouble(const std::string& line, double& out);
bool saveCsv(const std::string& path, Node* head, std::string& err);
bool saveReport(const std::string& path, Node* head, std::string& err);
void printMenu();
void printAllWithScores(Node* head);
void printNonRankingReasons(Node* head);

#endif
