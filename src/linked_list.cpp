#include "linked_list.h"
#include <iostream>
#include <iomanip>

Node* insertBack(Node* head, const Candidate& c) {
    Node* nodeBaru = new Node(c);
    if (head == nullptr) {
        return nodeBaru;
    }
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = nodeBaru;
    return head;
}

Node* insertFront(Node* head, const Candidate& c) {
    Node* nodeBaru = new Node(c);
    nodeBaru->next = head;
    return nodeBaru;
}

void displayList(Node* head) {
    if (head == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(12) << "Nama"
              << std::right << std::setw(10) << "Vol"
              << std::setw(8) << "Kual"
              << std::setw(8) << "Kont"
              << std::setw(10) << "Kebut"
              << std::setw(8) << "Jarak"
              << "  " << std::left << std::setw(16) << "Status" << "Alasan\n";
    Node* cur = head;
    while (cur != nullptr) {
        const Candidate& d = cur->data;
        std::cout << std::left << std::setw(8) << d.id
                  << std::setw(12) << d.nama
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(10) << d.volumeTersedia
                  << std::setw(8) << d.indeksKualitas
                  << std::setw(8) << d.kontinuitas
                  << std::setw(10) << d.kebutuhan
                  << std::setw(8) << d.jarak
                  << "  " << std::left << std::setw(16) << statusToString(d.status)
                  << d.alasanStatus << "\n";
        cur = cur->next;
    }
}

Node* findById(Node* head, const std::string& id) {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool idExists(Node* head, const std::string& id) {
    return findById(head, id) != nullptr;
}

bool updateById(Node* head, const std::string& id, const Candidate& updated) {
    Node* target = findById(head, id);
    if (target == nullptr) {
        return false;
    }
    target->data = updated;
    return true;
}

Node* deleteById(Node* head, const std::string& id, bool& deleted) {
    deleted = false;
    if (head == nullptr) {
        return nullptr;
    }
    if (head->data.id == id) {
        Node* nodeHapus = head;
        Node* headBaru = head->next;
        delete nodeHapus;
        nodeHapus = nullptr;
        deleted = true;
        return headBaru;
    }
    Node* prev = head;
    Node* cur = head->next;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            prev->next = cur->next;
            delete cur;
            cur = nullptr;
            deleted = true;
            return head;
        }
        prev = cur;
        cur = cur->next;
    }
    return head;
}

int countNodes(Node* head) {
    int n = 0;
    Node* cur = head;
    while (cur != nullptr) {
        n++;
        cur = cur->next;
    }
    return n;
}

void clearList(Node*& head) {
    Node* cur = head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    head = nullptr;
}
