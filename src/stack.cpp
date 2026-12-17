#include "stack.h"
#include <iostream>

void initStack(ActionStack& s) { s.top = -1; }
bool isEmpty(const ActionStack& s) { return s.top < 0; }
bool isFull(const ActionStack& s) { return s.top >= ActionStack::MAX - 1; }
int stackSize(const ActionStack& s) { return s.top + 1; }

bool push(ActionStack& s, const Action& a) {
    if (isFull(s)) return false;
    s.top++;
    s.items[s.top] = a;
    return true;
}

bool pop(ActionStack& s, Action& out) {
    if (isEmpty(s)) return false;
    out = s.items[s.top];
    s.top--;
    return true;
}

const Action* peek(const ActionStack& s) {
    if (isEmpty(s)) return nullptr;
    return &s.items[s.top];
}

std::string actionTypeToString(ActionType t) {
    switch (t) {
        case ActionType::ADD: return "ADD";
        case ActionType::UPDATE: return "UPDATE";
        case ActionType::DELETE_REC: return "DELETE";
    }
    return "UNKNOWN";
}

void printStack(const ActionStack& s) {
    if (isEmpty(s)) {
        std::cout << "(riwayat kosong)\n";
        return;
    }
    std::cout << "Riwayat aksi (top = terbaru, LIFO):\n";
    for (int i = s.top; i >= 0; i--) {
        const Action& a = s.items[i];
        std::cout << "- [" << actionTypeToString(a.type) << "] " << a.description << "\n";
    }
}
