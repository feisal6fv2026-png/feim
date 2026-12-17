#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "candidate.h"

struct Node {
    Candidate data;
    Node* next;
    Node(const Candidate& c) : data(c), next(nullptr) {}
};

Node* insertBack(Node* head, const Candidate& c);
Node* insertFront(Node* head, const Candidate& c);
void displayList(Node* head);
Node* findById(Node* head, const std::string& id);
bool updateById(Node* head, const std::string& id, const Candidate& updated);
Node* deleteById(Node* head, const std::string& id, bool& deleted);
int countNodes(Node* head);
void clearList(Node*& head);
bool idExists(Node* head, const std::string& id);

#endif
