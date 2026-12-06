#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// 1. Delete at the beginning
void deleteAtBeginning(struct Node** head) {
    if (*head == NULL) return;

    struct Node* tempNode = *head;
    *head = (*head)->next;
    free(tempNode);
}

// 2. Delete at the end
void deleteAtEnd(struct Node** head) {
    if (*head == NULL) return;

    // If only 1 node exists
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }

    struct Node* tempNode = *head;
    while (tempNode->next->next != NULL) {
        tempNode = tempNode->next;
    }

    free(tempNode->next);
    tempNode->next = NULL;
}

// 3. Delete at a desired position (1-based)
void deleteAtPosition(struct Node** head, int pos) {
    if (*head == NULL || pos < 1) return;

    if (pos == 1) {
        deleteAtBeginning(head);
        return;
    }

    struct Node* tempNode = *head;
    for (int i = 1; i < pos - 1 && tempNode != NULL; i++) {
        tempNode = tempNode->next;
    }

    // If position is out of bounds
    if (tempNode == NULL || tempNode->next == NULL) return;

    struct Node* nodeToDelete = tempNode->next;
    tempNode->next = nodeToDelete->next;
    free(nodeToDelete);
}