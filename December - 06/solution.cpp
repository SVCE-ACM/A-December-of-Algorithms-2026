#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;

    explicit Node(int value) : val(value), next(nullptr) {}
};

Node* readList(int length) {
    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < length; ++i) {
        int value;
        cin >> value;
        Node* node = new Node(value);
        if (!head) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    return head;
}

void removeNegativePrefix(Node*& head) {
    while (head && head->val < 0) {
        Node* negative = head;
        head = head->next;
        delete negative;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    Node* list1 = readList(n);
    Node* list2 = readList(m);
    removeNegativePrefix(list1);
    removeNegativePrefix(list2);

    Node dummy(0);
    Node* tail = &dummy;

    while (list1 && list2) {
        Node*& nextNode = (list1->val <= list2->val) ? list1 : list2;
        tail->next = nextNode;
        nextNode = nextNode->next;
        tail = tail->next;
    }
    tail->next = list1 ? list1 : list2;

    Node* merged = dummy.next;
    if (!merged) {
        cout << "[]\n";
        return 0;
    }

    bool first = true;
    while (merged) {
        if (!first) cout << ' ';
        cout << merged->val;
        first = false;

        Node* current = merged;
        merged = merged->next;
        delete current;
    }
    cout << '\n';
}
