/*
 * Doubly Linked List - Deleting Nodes
 * Week 5 - Data Structures
 *
 * Includes:
 *  - deleteFront
 *  - deleteEnd
 *  - deleteByValue (first occurrence)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

void printList(DNode* head) {
    printf("List: ");
    for (DNode* t = head; t != NULL; t = t->next) printf("%d ", t->data);
    printf("\n");
}

bool deleteFront(DNode** head) {
    if (*head == NULL) return false;
    DNode* del = *head;
    *head = del->next;
    if (*head) (*head)->prev = NULL;
    free(del);
    return true;
}

bool deleteEnd(DNode** head) {
    if (*head == NULL) return false;
    DNode* t = *head;
    while (t->next) t = t->next; // tail
    if (t->prev) t->prev->next = NULL;
    else *head = NULL; // only one node
    free(t);
    return true;
}

/* Delete first node with data == key */
bool deleteByValue(DNode** head, int key) {
    DNode* t = *head;
    while (t && t->data != key) t = t->next;
    if (!t) return false; // not found

    if (t->prev) t->prev->next = t->next;
    else *head = t->next; // deleting head

    if (t->next) t->next->prev = t->prev;

    free(t);
    return true;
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
    printList(head);

    deleteFront(&head);
    printList(head);

    deleteByValue(&head, 30);
    printList(head);

    deleteEnd(&head);
    printList(head);

    freeList(&head);
    return 0;
}
