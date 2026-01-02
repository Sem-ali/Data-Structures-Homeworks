
/*
 Week 4 Homework - Linked List Operations (C Language)
 Author: Student
*/

#include <stdio.h>
#include <stdlib.h>

/* =====================
   STRUCT DEFINITIONS
   ===================== */

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
} DNode;

/* =====================
   DOUBLY LINKED LIST
   ===================== */

// Add element to end of doubly linked list
void insertEndDoubly(DNode** head, int data) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        newNode->prev = NULL;
        *head = newNode;
        return;
    }

    DNode* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

// Insert element between nodes in doubly linked list
void insertBetweenDoubly(DNode* prevNode, int data) {
    if (prevNode == NULL) return;

    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    newNode->data = data;
    newNode->next = prevNode->next;
    newNode->prev = prevNode;

    if (prevNode->next != NULL)
        prevNode->next->prev = newNode;

    prevNode->next = newNode;
}

/* =====================
   SINGLY LINKED LIST
   ===================== */

// Recursive delete all nodes
void deleteAllRecursive(Node* head) {
    if (head == NULL)
        return;

    deleteAllRecursive(head->next);
    free(head);
}

// Create node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/* =====================
   CIRCULAR LINKED LIST
   ===================== */

// Create circular linked list node
Node* createCircular(Node* head, int data) {
    Node* newNode = createNode(data);

    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head;

    return head;
}

/* =====================
   MAIN FUNCTION
   ===================== */

int main() {
    // Doubly Linked List Demo
    DNode* dHead = NULL;
    insertEndDoubly(&dHead, 10);
    insertEndDoubly(&dHead, 20);
    insertBetweenDoubly(dHead, 15);

    // Singly Linked List Demo
    Node* sHead = createNode(1);
    sHead->next = createNode(2);
    sHead->next->next = createNode(3);
    deleteAllRecursive(sHead);

    // Circular Linked List Demo
    Node* cHead = NULL;
    cHead = createCircular(cHead, 5);
    cHead = createCircular(cHead, 10);
    cHead = createCircular(cHead, 15);

    printf("Week 4 Linked List operations executed successfully.\n");
    return 0;
}
