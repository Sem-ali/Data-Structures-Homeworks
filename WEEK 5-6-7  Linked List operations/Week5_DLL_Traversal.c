/*
 * Doubly Linked List - Traversal (Forward & Backward)
 * Week 5 - Data Structures
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;
    struct DNode *prev, *next;
} DNode;

DNode* newNode(int data) {
    DNode* n = (DNode*)malloc(sizeof(DNode));
    n->data = data;
    n->prev = n->next = NULL;
    return n;
}

void append(DNode** head, int data) {
    DNode* n = newNode(data);
    if (*head == NULL) { *head = n; return; }
    DNode* t = *head;
    while (t->next) t = t->next;
    t->next = n;
    n->prev = t;
}

void traverseForward(DNode* head) {
    printf("Forward: ");
    for (DNode* t = head; t != NULL; t = t->next) {
        printf("%d ", t->data);
    }
    printf("\n");
}

void traverseBackward(DNode* head) {
    if (!head) { printf("Backward: (empty)\n"); return; }
    DNode* t = head;
    while (t->next) t = t->next; // go to tail
    printf("Backward: ");
    for (; t != NULL; t = t->prev) {
        printf("%d ", t->data);
    }
    printf("\n");
}

void freeList(DNode** head) {
    DNode* t = *head;
    while (t) {
        DNode* nxt = t->next;
        free(t);
        t = nxt;
    }
    *head = NULL;
}

int main(void) {
    DNode* head = NULL;
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    append(&head, 40);

    traverseForward(head);
    traverseBackward(head);

    freeList(&head);
    return 0;
}
