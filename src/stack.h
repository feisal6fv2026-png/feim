#ifndef STACK_H
#define STACK_H

#include "candidate.h"
#include <string>

enum class ActionType { ADD, UPDATE, DELETE_REC };

struct Action {
    ActionType type = ActionType::ADD;
    Candidate before;
    Candidate after;
    std::string description;
};

struct ActionStack {
    static const int MAX = 200;
    Action items[MAX];
    int top = -1;
};

void initStack(ActionStack& s);
bool isEmpty(const ActionStack& s);
bool isFull(const ActionStack& s);
int stackSize(const ActionStack& s);
bool push(ActionStack& s, const Action& a);
bool pop(ActionStack& s, Action& out);
const Action* peek(const ActionStack& s);
void printStack(const ActionStack& s);
std::string actionTypeToString(ActionType t);

#endif
