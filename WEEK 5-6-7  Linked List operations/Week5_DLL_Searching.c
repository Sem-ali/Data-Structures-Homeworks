/*
 * Doubly Linked List - Searching (by value)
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

/* Returns pointer to the first node whose data == key, or NULL if not found */
DNode* search(DNode* head, int key) {
    for (DNode* t = head; t != NULL; t = t->next) {
        if (t->data == key) return t;
    }
    return NULL;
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
    append(&head, 5);
    append(&head, 15);
    append(&head, 25);
    append(&head, 35);

    int key = 25;
    DNode* found = search(head, key);
    if (found) {
        printf("Found %d at node address: %p\n", key, (void*)found);
    } else {
        printf("%d not found.\n", key);
    }

    freeList(&head);
    return 0;
}
