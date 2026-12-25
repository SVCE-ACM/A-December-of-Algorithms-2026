#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *next;
} Node;

Node *buildList(int count) {
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < count; i++) {
    Node *node = malloc(sizeof(Node));

if (node == NULL) {
    return head;
}

scanf("%d", &node->val);
        node->next = NULL;
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}

Node *mergeNonNegative(Node *l1, Node *l2) {
    // Negative nodes are at the front because lists are sorted
    while (l1 && l1->val < 0) l1 = l1->next;
    while (l2 && l2->val < 0) l2 = l2->next;

    Node dummy;
    dummy.next = NULL;
    Node *tail = &dummy;

    while (l1 && l2) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;

    return dummy.next;
}

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    Node *l1 = buildList(n);
    Node *l2 = buildList(m);

    Node *res = mergeNonNegative(l1, l2);

    if (!res) {
        printf("[]\n");
        return 0;
    }

    for (Node *cur = res; cur; cur = cur->next) {
        printf("%d", cur->val);
        if (cur->next) printf(" ");
    }
    printf("\n");

    return 0;
}
